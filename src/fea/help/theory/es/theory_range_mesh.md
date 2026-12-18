# Generador de mallas Range - Manual de teoría y guía del usuario

Este documento describe el generador de mallas tetraédricas de Range FEA,
`range-element-lib`: la geometría que acepta, los algoritmos con los que llena
esa geometría de elementos, el significado de sus controles de calidad, la
interfaz gráfica y un ejemplo de mallado resuelto.

El generador **Range** lo utiliza **Generar malla 3D** para producir mallas de
volumen tetraédricas.

El generador prepara la discretización sobre la que se resuelve un problema
físico. No resuelve ninguna ecuación de campo, no asigna materiales ni demuestra
que una solución sea independiente de su malla. Los manuales de los problemas
correspondientes, como [Flujo de fluidos](theory_fluid.md) y
[Transferencia de calor](theory_heat.md), explican esas partes de un análisis.

**Contenido**

1. [Fundamentos teóricos](#1-fundamentos-teóricos)
2. [Interfaz gráfica](#2-interfaz-gráfica)
3. [Tutorial - mallar un cubo unitario](#3-tutorial---mallar-un-cubo-unitario)
4. [Comprobar una malla](#4-comprobar-una-malla)
5. [Limitaciones y resolución de
   problemas](#5-limitaciones-y-resolución-de-problemas)
6. [Interfaz de la biblioteca](#6-interfaz-de-la-biblioteca)

---

## 1. Fundamentos teóricos

### 1.1 Dominio, geometría de entrada y restricciones

Sea `Omega` la región tridimensional que se va a mallar. Su contorno viene dado
por triángulos planos. Otros triángulos pueden separar materiales o subdominios
dentro de `Omega`, y las aristas prescritas pueden representar líneas o detalles
geométricos que deben sobrevivir al mallado.

Esta descripción es un **complejo lineal a trozos**: la geometría se compone de
puntos, segmentos rectos y piezas planas. Una superficie CAD curva se representa
mediante sus triángulos de superficie; el generador no dispone de una superficie
CAD subyacente sobre la que proyectar un nodo nuevo.

| Entrada | Significado |
|---|---|
| Nodos | Coordenadas, un marcador de punto opcional y un valor positivo opcional de tamaño de malla |
| Triángulos | El contorno exterior y las interfaces internas, con marcadores de superficie |
| Aristas | Segmentos prescritos, con marcadores de línea |
| Tetraedros existentes | Volúmenes de origen e interfaces opcionales para la reconstrucción |

Los marcadores son identificadores enteros. Permiten a la aplicación volver a
asociar las entidades generadas con los grupos de puntos, líneas, superficies y
volúmenes. La propia biblioteca no interpreta un marcador como un material, una
condición de contorno ni una unidad física.

Una superficie debe ser **cerrada y conforme**. Los triángulos pueden
encontrarse en un vértice común o a lo largo de una arista común completa. Un
cruce, un hueco o un vértice situado en el interior de la arista de otro
triángulo sin la división correspondiente no forman un contorno conforme. Las
restricciones explícitas de línea sobre una superficie también necesitan una
conectividad de superficie compatible. Se recomienda una orientación coherente
de la superficie.

Hay que distinguir entre los requisitos de entrada de la biblioteca y el flujo
de trabajo de la aplicación. En la aplicación, **Comprobar la integridad de la
superficie** puede intentar dividir los elementos que se intersecan antes de
llamar al generador. Ese preprocesamiento pertenece a `range-model-lib`; no lo
realiza el propio `RTetraMesher`.

### 1.2 Tetraedros y medidas geométricas

Un tetraedro lineal tiene cuatro posiciones de vértice `a`, `b`, `c` y `d`. Se
definen

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

El generador ordena los vértices de salida de modo que `D > 0`. Un determinante
nulo significa un tetraedro plano; un determinante negativo significa que el
orden de los vértices está invertido. Los diagnósticos numéricos también
rechazan los volúmenes no finitos.

Las seis longitudes de arista son `l_ij = |x_j - x_i|`. No deben confundirse dos
medidas de forma que utiliza el generador:

| Medida | Definición | Tetraedro regular |
|---|---|---|
| Relación radio/arista `q_R` | Radio de la esfera circunscrita `R` dividido por la arista más corta `l_min` | `sqrt(6)/4`, aproximadamente `0.6123724` |
| Relación de aspecto `q_A` | Arista más larga `l_max` dividida por la altura menor `h_min` | `sqrt(3/2)`, aproximadamente `1.224745` |
| Ángulo diedro mínimo | Menor ángulo interno entre dos caras del tetraedro | aproximadamente `70.52878 degrees` |

La **relación radio/arista** controla el refinamiento. La **relación de
aspecto** es una estadística que se informa. Por tanto, un límite radio/arista
de `1.6` no significa un límite de relación de aspecto de `1.6`.

Si `A_i` es el área de la cara opuesta al vértice `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

El centro de la esfera circunscrita `o = a + r` se obtiene de

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Para normales de caras orientadas de forma coherente `n_i` y `n_j`, el ángulo
diedro interno puede evaluarse como

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

con conversión a grados. Esta forma conserva los ángulos pequeños con más
fiabilidad que restar valores casi iguales en un cálculo de arcocoseno.

Un **elemento astilla** (sliver) puede tener aristas de longitudes comparables y
aun así un volumen casi nulo. Las longitudes de arista o la relación
radio/arista por sí solas son, por tanto, comprobaciones de calidad
insuficientes: revise también los ángulos diedros y el número de elementos casi
planos.

### 1.3 Tetraedralización de Delaunay inicial

`RDelaunayTetrahedralizer` parte de los puntos de entrada. Selecciona un
tetraedro inicial no degenerado e inserta los puntos restantes con una
construcción incremental de **Bowyer-Watson**:

1. Localizar el nuevo punto en la tetraedralización actual.
2. Encontrar la cavidad conexa de tetraedros cuyas esferas circunscritas lo
   contienen.
3. Eliminar esos tetraedros.
4. Unir el nuevo punto con el contorno triangular de la cavidad.
5. Actualizar la información de vecinos y de localización de vértices.

Una tetraedralización de Delaunay satisface la condición de la esfera vacía: la
esfera circunscrita abierta de un tetraedro no contiene ningún otro punto de
entrada. Es una disposición inicial útil, pero no reproduce cada triángulo de
superficie prescrito ni garantiza un buen ángulo diedro mínimo.

Antes de la inserción, los puntos se ordenan a lo largo de una curva que llena
el espacio, de modo que las posiciones sucesivas suelan estar próximas. Las
coordenadas duplicadas detectadas durante la inserción se asignan a un vértice
activo existente. No se trata de una soldadura general de nodos cercanos ni de
una reparación de superficie. Los datos de salida directos pueden conservar
entradas duplicadas sin usar, porque se mantienen las posiciones de los nodos de
entrada en la lista de nodos.

El exterior de la envolvente convexa se representa mediante **tetraedros
fantasma** con un vértice en el infinito. Proporcionan un exterior explícito
para la localización de puntos y la posterior clasificación de regiones; nunca
se exportan como elementos finitos.

### 1.4 Predicados robustos y tolerancia geométrica

Dos predicados rigen las decisiones topológicas:

| Predicado | Decisión |
|---|---|
| `orient3d(a,b,c,d)` | En qué lado del plano que pasa por tres puntos se encuentra el cuarto punto |
| `inSphere(a,b,c,d,p)` | Si `p` está dentro, fuera o sobre la esfera circunscrita de un tetraedro orientado positivamente |

`RGeometricPredicates` evalúa primero una expresión en coma flotante con una
cota de error. Un signo incierto se evalúa de nuevo con expansiones en coma
flotante. Las configuraciones exactamente coesféricas se resuelven mediante una
perturbación simbólica determinista basada en el orden de los puntos, y no
moviendo físicamente los nodos.

Estos predicados protegen las decisiones de signo. Las coordenadas, los centros
de las esferas circunscritas, las posiciones de suavizado y la mayoría de los
valores de calidad siguen siendo magnitudes en coma flotante. Unos predicados
exactos no hacen exacta toda la geometría construida ni recuperable cualquier
entrada con restricciones.

La **tolerancia de coplanaridad** adimensional tiene otra función. Los
triángulos de superficie vecinos con el mismo marcador pueden pertenecer a una
misma faceta cuando sus normales cumplen la prueba angular

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

y los triángulos se encuentran en lados opuestos de su arista común. La malla
utiliza también tolerancias de orientación escaladas para evitar crear celdas
numéricamente planas cerca de un plano. Esta opción no es una distancia absoluta
para fusionar superficies cercanas cualesquiera ni para cerrar huecos.

### 1.5 Recuperación del contorno y facetas planas

En la malla de Delaunay inicial pueden faltar aristas o triángulos prescritos.
La recuperación del contorno los incorpora a la malla tetraédrica.

El contorno de trabajo contiene **subsegmentos** y **subcaras**. Un subsegmento
es una arista que no debe desaparecer por intercambio: una línea explícita, el
borde de un grupo de superficies, una arista viva u otra arista que separe
facetas. Una subcara es un triángulo de la triangulación actual del contorno.

Los triángulos coplanares vecinos con el mismo marcador, no separados por un
subsegmento, forman una **faceta**. El contorno de la faceta está prescrito; sus
diagonales internas pueden cambiar. Por ello, una superficie plana puede tener
una disposición de triángulos distinta tras la generación, aunque se conserven
su forma y su grupo de superficies.

Los subsegmentos que faltan se tratan antes que las subcaras que faltan. La
recuperación puede:

- adoptar una diagonal compatible o una triangulación validada de una zona plana
  ya presente en la malla de volumen;
- dividir un segmento con restricción;
- insertar un nodo en una faceta y sustituir su triangulación de superficie
  local;
- reintentar en el centroide de un triángulo una colocación fallida en el centro
  de la esfera circunscrita.

La sustitución de una zona plana se comprueba antes de confirmarla, incluidos su
contorno, aristas con restricción, conjunto de vértices, área, orientación y
marcador de superficie. Así se evita imponer una elección concreta de diagonales
planas mediante subdivisiones repetidas.

Un punto insertado sustituye una cavidad de volumen cuyo contorno es visible
desde ese punto. Las subcaras de contorno recuperadas bloquean las cavidades,
salvo que esas subcaras se estén sustituyendo explícitamente. De este modo el
refinamiento evita atravesar una pared o una interfaz de materiales ya
recuperada.

La recuperación tiene salvaguardas de longitud y de trabajo. La escala mínima de
división actual se basa en la diagonal de la caja envolvente del modelo
`L_model`:

```
l_split = 1e-8 * L_model
```

Un detalle con restricción puede alcanzar este límite por divisiones repetidas
incluso cuando la superficie original tiene triángulos mucho mayores. Un fallo a
esa escala es un fallo de la recuperación, no una prueba de que los triángulos
de entrada se intersequen.

### 1.6 Eliminación del exterior y clasificación de regiones

Tras la recuperación, los triángulos actúan como barreras en el grafo de
adyacencia de los tetraedros. La clasificación se propaga primero desde los
tetraedros fantasma sin cruzar esas barreras. Todas las celdas finitas
alcanzadas están fuera del dominio y se excluyen de la malla exportada.

Cada conjunto conexo restante de tetraedros se convierte en una **región**. Esto
permite sólidos separados e interfaces internas conformes entre materiales.

Una carcasa interior cerrada no es automáticamente una cavidad vacía. Separa
otra región acotada, que también se malla. Un agujero pasante conectado con el
exterior es distinto: su espacio vacío es accesible desde el exterior.
`RTetraMeshData` no tiene una entrada explícita de semillas de agujero para
eliminar una región cerrada cualquiera. Compruebe las regiones conservadas al
modelar carcasas anidadas.

### 1.7 Refinamiento: tamaño, forma e invasión

Con **Malla de calidad** activado, `RTetraMeshRefiner` coloca las celdas
inaceptables en una cola de prioridad. Las infracciones de tamaño se tratan
antes que las de forma.

Un tetraedro puede marcarse para refinarse cuando incumple cualquiera de los
criterios activos:

```
V > V_max                          criterio de volumen máximo
R / l_min > q_max                  criterio radio/arista
theta_min,free < theta_requested    criterio de ángulo diedro
R > 0.75 * h                       criterio de la función de tamaño de malla
```

`h` es la media de los valores positivos de tamaño de malla en los nodos de
vértice de la celda. Los tamaños de los nodos nuevos se interpolan a partir de
la información de malla existente. Cuando están activos tanto el volumen máximo
como una función de tamaño, ambos pueden marcar una celda como demasiado grande.

La función de tamaño es una escala local deseada, no la promesa de que cada
arista quede entre las longitudes de arista mínima y máxima introducidas en la
interfaz. La prueba real de la celda usa el radio de la esfera circunscrita.
Como referencia, un tetraedro regular de longitud de arista `a` tiene

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

El refinamiento propone el centro de la esfera circunscrita. Si alcanzarlo o
insertarlo invadiera una arista o cara con restricción, se considera en su lugar
dividir ese elemento del contorno. Las inserciones también están sujetas a
comprobaciones de separación mínima y de protección de detalles. A las
inserciones aceptadas les sigue una reparación local, y las celdas malas recién
creadas vuelven a la cola.

Un par de caras prescritas fija el ángulo diedro entre ellas. Al comprobar el
ángulo diedro mínimo solicitado, el generador separa esos ángulos **restringidos
por la geometría** de los ángulos libres. La subdivisión no puede eliminar un
ángulo impuesto por la superficie de entrada sin cambiar esa superficie.

El refinamiento está acotado por pasadas, límites de reintentos, longitudes
mínimas, salvaguardas de separación y presupuestos de nodos. Puede devolver una
malla válida que aún no alcance los objetivos de calidad o tamaño. Son la
advertencia y los recuentos finales, y no solo la finalización correcta, los que
indican si se alcanzaron esos objetivos.

### 1.8 Optimización local acotada

`RTetraMeshOptimizer` realiza una reparación inicial tras la clasificación. Con
el mallado de calidad activado, realiza también una optimización final después
del refinamiento. Las reparaciones son operaciones locales, entre ellas
intercambios de caras y aristas, la reubicación de vértices interiores añadidos
aptos y ensayos acotados de sustitución de zonas o de colocación de puntos en
celdas difíciles.

El optimizador comprueba en las sustituciones propuestas el volumen positivo, la
conectividad, la coherencia de las regiones, las caras y aristas prescritas y la
aceptación de la calidad. Los vértices del contorno no se suavizan fuera de su
superficie. Los vértices de entrada originales no son aptos para las operaciones
de reubicación de vértices interiores añadidos.

La evaluación de la calidad incluye la relación media

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 sobre las seis aristas )
```

que vale `1` para un tetraedro regular y tiende a `0` a medida que la celda se
aplana. Se considera junto con las medidas radio/arista y de ángulos diedros,
con reglas de aceptación propias de cada etapa.

No se afirma alcanzar un óptimo global ni terminar con calidad perfecta. Los
barridos ordenados, las visitas a zonas y los intentos de colocación tienen
presupuestos finitos. Un mensaje sobre un presupuesto de cola alcanzado describe
un límite de trabajo; no equivale a un elemento no válido ni a una recuperación
del contorno fallida.

### 1.9 Salida lineal y cuadrática

La malla geométrica se genera con tetraedros de cuatro nodos. Para la salida
**Cuadrático (segundo orden)**, se añade después un nodo en el punto medio de
cada arista única, compartido por los elementos incidentes en esa arista:

| Entidad | Lineal | Cuadrática |
|---|---|---|
| Arista | 2 nodos de vértice | 2 nodos de vértice y 1 nodo de mitad de arista |
| Triángulo | 3 nodos de vértice | 3 nodos de vértice y 3 nodos de mitad de arista |
| Tetraedro | 4 nodos de vértice | 4 nodos de vértice y 6 nodos de mitad de arista |

Para las coordenadas baricéntricas del tetraedro `L_0` a `L_3`, las funciones de
forma cuadráticas estándar asociadas a esos nodos son

```
N_i  = L_i * (2 * L_i - 1)     vértice i
N_ij = 4 * L_i * L_j           arista i-j
```

Los nodos de mitad de arista permanecen en aristas rectas. Elegir el segundo
orden no proyecta un contorno facetado sobre una superficie CAD curva, no mejora
la forma de las celdas lineales subyacentes ni realiza otra pasada de
refinamiento. Las estadísticas de calidad usan la geometría de los nodos de
vértice; los nodos de mitad de arista añadidos se cuentan por separado.

La salida cuadrática tampoco implica que todos los solucionadores físicos
admitan esos tipos de elemento. Consulte el manual del problema correspondiente
antes de elegir el orden para un análisis.

### 1.10 Reconstrucción y transferencia de resultados

**Reconstruir la malla (reutilizar los nodos actuales)** proporciona los
tetraedros existentes como información adicional sobre las regiones y sus
interfaces. Las caras que separan marcadores de volúmenes de origen distintos se
recuperan aunque el modelo no tenga allí triángulos de superficie explícitos.

Aun así, la reconstrucción comienza con una nueva tetraedralización de los nodos
de vértice de entrada. No conserva todos los elementos antiguos, todas las caras
antiguas ni los números de elemento antiguos. Las regiones de salida se asocian
a los marcadores de los volúmenes de origen muestreando los tetraedros de
origen. Revise las asignaciones de regiones y materiales tras un remallado
complejo.

En la aplicación, una entrada de segundo orden se reduce a la geometría de los
nodos de vértice antes de la generación. Si se solicita una salida de segundo
orden, se crean nuevos nodos de mitad de arista. Quien llame directamente a la
biblioteca debe gestionar por sí mismo la conversión de entrada correspondiente.

De **Conservar los resultados calculados** se encarga `RMeshResultsInterpolator`
en `range-model-lib`. Las variables nodales se transfieren mediante
interpolación en los elementos; las variables de elemento toman los valores de
los elementos de origen localizados del tipo adecuado. Cuando la nueva posición
queda fuera de la malla antigua, puede usarse la información del elemento más
cercano.

Esta transferencia no es una nueva solución ni una proyección conservativa de
masa, energía o fuerzas. Compruebe los balances y resuelva de nuevo antes de
aceptar los resultados remallados.

---

## 2. Interfaz gráfica

Abra `Geometría` -> `Volumen` -> `Generar malla tetraédrica` para mostrar
**Generar malla 3D**. La descripción más breve de la acción está en [Generar
malla
tetraédrica](../../actions/es/action_geometry-volume_generate_tetrahedra.md).

Para generar la geometría no se necesita ni un material ni un tipo de problema.
Se necesitan más tarde, para el análisis que la utiliza.

### 2.1 Orden y comprobaciones de la geometría

| Control | Significado para el generador Range |
|---|---|
| Orden de los elementos | Salida lineal o cuadrática; se preselecciona el orden de una malla de volumen existente |
| Comprobar la integridad de la superficie | Intenta dividir las intersecciones antes de la generación; activado de forma predeterminada en un modelo sin volúmenes |
| Reconstruir la malla (reutilizar los nodos actuales) | Usa las regiones tetraédricas e interfaces existentes; disponible cuando ya existen volúmenes |
| Conservar los resultados calculados | Interpola las variables existentes a la nueva malla; disponible cuando existen variables |

La aplicación malla una copia de trabajo. El modelo generado se devuelve a la
sesión tras una generación y consolidación correctas. La versión del modelo
anterior a la generación la guarda la tarea de mallado de la aplicación.

El procesamiento de la integridad de la superficie no sustituye la inspección de
la geometría. Una superficie sin intersecciones aún puede tener un hueco, un
nodo colgante, interfaces incompatibles o detalles que la recuperación no pueda
resolver.

### 2.2 Controles de calidad

| Control | Significado |
|---|---|
| Malla de calidad | Activa el refinamiento de tamaño/calidad y la optimización final; la recuperación del contorno y la reparación inicial se realizan aunque esté desactivado |
| Volumen máximo del elemento | Volumen superior solicitado, positivo; `0` desactiva ese criterio concreto |
| Generar función de tamaño de malla | Construye una escala deseada variable en el espacio a partir de una variable de resultado existente |
| Variable de origen | El resultado cuyo gradiente espacial gobierna el campo de tamaño, incluidos los cambios de dirección de los resultados vectoriales |
| Longitud mínima de arista | Valor inferior deseado del campo de tamaño, asignado a los lugares de gran variación |
| Longitud máxima de arista | Valor superior deseado del campo de tamaño, asignado a los lugares de poca variación |

Los controles del campo de tamaño requieren una variable existente y solo se
usan cuando **Malla de calidad** y **Generar función de tamaño de malla** están
ambos activados. La función de tamaño no se genera simplemente al volver a abrir
el cuadro de diálogo: es una opción explícita. Elija longitudes positivas cuyo
mínimo no sea mayor que el máximo. El campo de tamaño sigue el **cambio por
unidad de distancia**, no el valor ni la magnitud del resultado seleccionado.
Para cada elemento, el indicador es el mayor cambio direccional entre pares de
nodos

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

donde el numerador es la norma euclídea de las diferencias de componentes en los
resultados vectoriales. Por ello, un campo de velocidad que cambia de dirección
puede solicitar refinamiento incluso con rapidez constante. Los resultados de
elemento se interpolan primero a los nodos. Cada nodo recibe el mayor indicador
de sus elementos incidentes.

Los gradientes nulos y los que no superan `0.001` veces el gradiente más fuerte
usan **Longitud máxima de arista**. Las diferencias del orden del redondeo en
coma flotante se ignoran. Los gradientes más fuertes reducen el tamaño
solicitado hacia **Longitud mínima de arista**; el cuadro de diálogo se satura
en la mitad del gradiente más fuerte. La comparación es relativa dentro del
campo seleccionado, no un umbral absoluto en unidades de temperatura, presión u
otra variable. Un gradiente uniforme no nulo solicita un tamaño uniforme. Un
campo constante solicita en todas partes el tamaño mayor.

El campo de tamaño no elimina nodos existentes ni desactiva otros criterios de
refinamiento. Para evitar que un límite global de volumen pequeño fuerce el
refinamiento en regiones planas, ponga **Volumen máximo del elemento** a `0` o
elija un límite adecuadamente grueso, y ponga **Longitud máxima de arista** en
la escala gruesa deseada. Las restricciones de calidad de los elementos y la
recuperación del contorno aún pueden exigir un refinamiento local.

Los valores predeterminados actuales de la aplicación incluyen un límite
radio/arista de `1.6`, un volumen máximo de `0.1 m^3`, elementos lineales y el
mallado de calidad activado. La aplicación pasa al generador Range un objetivo
de ángulo diedro mínimo de **10 grados**. La relación radio/arista, el objetivo
de ángulo diedro, la tolerancia y el presupuesto de nodos de la biblioteca no
tienen controles propios en este cuadro de diálogo. La sección 6 distingue los
valores predeterminados directos de la biblioteca de los ajustes de la
aplicación.

### 2.3 Unidades y escala del modelo

La aplicación indica el volumen en `m^3` y las longitudes del campo de tamaño en
`m`. Asegúrese de que las coordenadas importadas usan la escala prevista antes
de fijar cualquiera de los valores. Un modelo importado mil veces demasiado
grande tiene volúmenes mil millones de veces demasiado grandes.

La biblioteca por sí sola no asigna ningún sistema de unidades. Si sus
coordenadas usan una unidad de longitud `U`, los tamaños de malla usan `U` y los
límites de volumen `U^3`. Los ángulos están en grados y las relaciones de forma
son adimensionales.

En un refinamiento tridimensional aproximadamente uniforme, reducir a la mitad
la escala de longitud puede requerir unas ocho veces más celdas. Los detalles
del contorno, las reparaciones de calidad y las restricciones pueden modificar
sustancialmente esa estimación.

---

## 3. Tutorial - mallar un cubo unitario

Este ejemplo separa las comprobaciones de la malla de cualquier solución física.
Use un cubo solo de superficie que se extienda de `(0,0,0)` a `(1,1,1)` en
metros, con seis caras cerradas. Una versión triangulada tiene ocho vértices y
doce triángulos. La sección 6.2 ofrece un ejemplo completo de la biblioteca para
exactamente esa geometría.

Las comprobaciones analíticas son

```
Volumen del dominio = 1 m^3
Área exterior       = 6 m^2
```

### Paso 1 - inspeccionar la superficie

Cree o importe el cubo cerrado, confirme sus dimensiones y compruebe si hay
aristas abiertas, caras duplicadas o conectividad incoherente. Una superficie
que solo parece cerrada en pantalla puede contener nodos distintos en la misma
posición aparente.

Guarde el modelo antes de cambiar su malla. Conserve los grupos de superficies
si distintas caras van a recibir después condiciones de contorno diferentes.

### Paso 2 - elegir el generador y un tamaño moderado

Abra **Generar malla 3D** y ajuste:

| Ajuste | Valor |
|---|---|
| Generador de mallas | Range |
| Orden de los elementos | Lineal (primer orden) |
| Comprobar la integridad de la superficie | Activado |
| Reconstruir la malla (reutilizar los nodos actuales) | Desactivado en este modelo solo de superficie |
| Conservar los resultados calculados | Desactivado; el ejemplo no tiene variables de solución |
| Malla de calidad | Activado |
| Volumen máximo del elemento | `0.01 m^3` |
| Generar función de tamaño de malla | Desactivado |

Haga clic en **Aceptar**. El generador recupera la superficie, clasifica la
región encerrada, refina las celdas y optimiza la malla.

### Paso 3 - leer el resultado antes de resolver

Confirme que se creó un volumen y que no se informó de elementos no válidos. La
suma de los volúmenes de los tetraedros debe ser `1 m^3` y el área exterior debe
seguir siendo `6 m^2`, con precisión numérica.

Si todos los elementos cumplen `V <= 0.01 m^3`, se necesitan al menos 100
tetraedros para llenar este cubo. Es una cota inferior, no una predicción del
número exacto de celdas: los criterios de forma pueden exigir más celdas, y una
advertencia puede indicar un objetivo de tamaño no cumplido.

Revise los rangos de calidad, los histogramas y los contadores de advertencias.
El mensaje de que la generación terminó correctamente no sustituye la
comprobación de esos valores.

### Paso 4 - refinar y comparar

Repita el proceso con `Volumen máximo del elemento = 0.00125 m^3`, conservando
una copia de la primera malla. Esto divide el objetivo de volumen por ocho y
reduce aproximadamente a la mitad la escala de longitud del tetraedro regular.

Ambas mallas deben representar el mismo cubo y conservar sus grupos de
superficies. Sus números de nodos, números de elementos y diagonales internas no
tienen por qué guardar una proporción fija. Cuando haya un problema físico
asignado, compare también un resultado adecuado en las dos mallas; la validez
geométrica por sí sola no demuestra la convergencia de la solución.

### Paso 5 - comparar la salida cuadrática

Genere de nuevo la primera malla con **Cuadrático (segundo orden)**
seleccionado. Con los demás ajustes de generación idénticos, la conversión final
añade nodos de mitad de arista compartidos a la topología lineal. No mejora las
medidas de calidad de los nodos de vértice. Revise el recuento separado de nodos
de mitad de arista y compruebe que el solucionador físico elegido acepta
elementos cuadráticos antes de ejecutarlo.

---

## 4. Comprobar una malla

### 4.1 Geometría, topología y grupos

Compruebe lo siguiente antes de confiar en una malla generada:

- Existen las regiones esperadas; ninguna región encerrada se ha confundido con
  un hueco.
- Las interfaces internas separan los grupos de volúmenes previstos.
- El área de la superficie exterior y el volumen total encerrado concuerdan con
  el modelo previsto.
- Los marcadores de superficie, línea y punto siguen correspondiendo a los
  grupos y condiciones previstos en la aplicación.
- El recuento de elementos no válidos es cero y cada tetraedro exportado tiene
  un volumen con signo positivo.

En una malla cerrada, una cara triangular exterior pertenece a un tetraedro. Una
cara interna ordinaria pertenece a dos tetraedros. Con `T` tetraedros y `F_ext`
caras exteriores, el número de caras triangulares únicas cumple

```
F = (4 * T + F_ext) / 2
```

para una malla tetraédrica conforme de tipo variedad (manifold). Los triángulos
de las interfaces internas entre materiales también los comparten dos
tetraedros; no son caras exteriores.

### 4.2 Estadísticas y poblaciones de los histogramas

La generación detallada imprime tablas alineadas al estilo de Range con los
recuentos de entrada y salida, los mínimos/máximos de calidad e histogramas.

| Tabla o campo | Interpretación |
|---|---|
| Nodos de entrada y triángulos de superficie | Los datos suministrados al generador, antes de añadir nodos |
| Aristas de entrada con restricción | Segmentos explícitos y derivados de la geometría tras inicializar el contorno; no solo los elementos de línea dibujados originalmente |
| Semillas de agujero | Cero, porque el tipo de entrada no tiene una lista explícita de semillas de agujero |
| Nodos generados | Nodos de vértice y, en la salida cuadrática, los nodos de mitad de arista adicionales |
| Caras del contorno exterior | Caras incidentes en un solo tetraedro exportado |
| Caras en facetas de entrada | Triángulos de contorno e interfaz recuperados |
| Nodos añadidos en facetas/segmentos/interior | Dónde se insertaron nodos de Steiner |
| Nodos de mitad de arista | Nodos añadidos por la conversión cuadrática final, aparte del refinamiento |
| Ángulos de entrada mínimos | Ángulos en los triángulos de entrada originales y entre facetas de entrada incidentes, no ángulos de las celdas de salida |

El histograma de la relación de aspecto tiene **una muestra por tetraedro
válido**. Los histogramas de ángulos de caras tienen **doce muestras por
tetraedro válido**, tres por cada una de sus cuatro caras. Los histogramas de
ángulos diedros tienen **seis muestras por tetraedro válido**. Una cara interna
contribuye a través de sus dos celdas incidentes; el histograma de ángulos de
caras no es un histograma de triángulos de contorno únicos.

Las clases de los histogramas son:

- Relación de aspecto: umbrales `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, y
  después la clase superior no acotada. Un umbral exacto se incluye en la clase
  inferior.
- Ángulos de caras: clases de diez grados de `0` a `180 degrees`.
- Ángulos diedros: `0-5`, `5-10`, clases de diez grados hasta `70-80`, `80-110`,
  clases de diez grados hasta `160-170`, y después `170-175` y
  `175-180 degrees`.

Las celdas no válidas se cuentan por separado y se excluyen del cálculo de
rangos e histogramas. Un recuento bajo en el histograma no debe ocultar un
número no nulo de elementos no válidos.

### 4.3 Advertencias de calidad

El resumen final de restricciones es más específico que un único ángulo mínimo:

| Contador | Significado |
|---|---|
| Radio/arista | Celdas que superan el objetivo radio/arista activo |
| Diedro | Celdas con un ángulo por debajo del objetivo que no está entre dos caras prescritas |
| Volumen/tamaño | Celdas que incumplen el criterio activo de volumen o de radio circunscrito/función de tamaño |
| Casi planas | Celdas con `6*V/l_max^3 < 1e-12` |
| No válidas | Celdas con conectividad no válida, volumen no positivo o volumen no finito |
| Ángulos restringidos por la geometría | Celdas con un ángulo por debajo del objetivo entre caras prescritas |

El valor `p95` radio/arista es el percentil 95 empírico de los valores
radio/arista de las celdas. No es un percentil de la relación de aspecto. Revise
tanto la distribución como sus peores celdas; un buen percentil puede coexistir
con unos pocos elementos muy malos.

El informe de ángulos inferiores a un grado distingue los pares de caras
internas/libres y los pares de caras prescritas. Una celda puede aparecer en
ambas categorías, por lo que esos recuentos no deben sumarse sin más como
conjuntos disjuntos.

La **advertencia de elementos astilla** de la aplicación es otra comprobación,
independiente, basada en relaciones de distancias entre nodos. Puede señalar
tanto elementos de superficie como de volumen. No es idéntica a la prueba de
ángulo diedro mínimo ni a la de elementos casi planos del generador.

### 4.4 Progreso, perfilado y exportación de diagnóstico

Las etiquetas de progreso distinguen la preparación, la recuperación del
contorno, el refinamiento, la reparación, la optimización, la conversión
cuadrática y los diagnósticos. Los porcentajes describen la lista de trabajo
medida en ese momento, no un porcentaje del tiempo total ni una estimación del
tiempo restante. El trabajo adaptativo puede crecer cuando una división crea más
celdas.

El registro informa también de los tiempos de las fases y de contadores de
trabajo como evaluaciones de calidad, aciertos de caché, búsquedas en el entorno
de los vértices, visitas a zonas y presupuestos alcanzados. Ayudan a identificar
si una ejecución larga dedica su tiempo a recuperar geometría, a añadir nodos o
a intentar reparaciones locales de calidad.

Quien llame directamente a la biblioteca puede definir `qualityReportPath` para
solicitar un informe de diagnóstico JSON. Incluye el resumen de calidad y hasta
50 de las peores celdas, sus vecinas, restricciones e información sobre los
intentos de reparación. Esta opción no tiene un control propio en el cuadro de
diálogo **Generar malla 3D**.

### 4.5 Convergencia de malla de un resultado físico

Una malla geométricamente válida es necesaria, pero no garantiza una solución
precisa por elementos finitos. Repita el análisis en una malla más fina y
compare la magnitud que importa: un desplazamiento, un flujo de calor, una caída
de presión, una fuerza de reacción u otra magnitud relevante.

Una función de tamaño gobernada por un resultado usa las diferencias de una
variable existente para solicitar más detalle. No es un estimador de error
certificado. Reinterpolar resultados antiguos en una malla más fina sin resolver
de nuevo no constituye un estudio de convergencia.

---

## 5. Limitaciones y resolución de problemas

### 5.1 Limitaciones geométricas y numéricas

- **Solo geometría plana a trozos.** El refinamiento de la superficie sigue la
  triangulación suministrada. La curvatura CAD no se recupera a partir de un
  archivo STL ni insertando puntos medios.
- **Se requiere una entrada conforme.** La biblioteca no realiza reparaciones
  CAD arbitrarias, uniones booleanas, cierre de huecos ni reparación de
  intersecciones. El preprocesamiento de la aplicación es un intento
  independiente y acotado de mejorar la entrada.
- **Sin semillas de agujero explícitas.** Se malla cada región acotada que queda
  tras la clasificación del exterior. Las carcasas anidadas no solicitan por sí
  solas una cavidad cerrada vacía.
- **Sin garantía universal de calidad.** Los ángulos agudos, los detalles
  estrechos y las restricciones protegidas pueden impedir que se alcancen los
  objetivos solicitados de radio/arista, ángulo o tamaño.
- **Trabajo acotado.** Los límites de nodos, pasadas, separación y zonas evitan
  una reparación indefinida; pueden dejar infracciones de calidad o terminar la
  recuperación del contorno con un error.
- **Mallas de volumen tetraédricas.** El generador no crea mallas hexaédricas,
  capas límite prismáticas, mallas de Delaunay ponderadas ni una malla con campo
  de tamaño anisótropo direccional.
- **La reconstrucción cambia la conectividad.** Conserva la geometría de los
  nodos de vértice de entrada y usa las regiones antiguas, pero no promete
  mantener los números de elemento antiguos ni todas las diagonales antiguas.
- **La transferencia de resultados requiere verificación.** La interpolación no
  es una reasignación conservativa ni una solución de equilibrio.

### 5.2 Interpretar los resultados habituales

| Resultado | Comprobación o acción siguiente |
|---|---|
| Los triángulos no encierran ningún volumen | Revisar huecos, costuras desconectadas y caras que falten; una carcasa visualmente cerrada puede estar topológicamente abierta |
| Una arista o un triángulo del contorno no se puede dividir | Leer el motivo de rechazo indicado, los identificadores de nodos, las coordenadas precisas y la escala mínima de división; examinar el detalle local antes de cambiar las tolerancias |
| No se encontraron intersecciones de triángulos, pero la recuperación falla | Comprobar la conformidad, la escala de los detalles y los límites numéricos de la recuperación; la comprobación de intersecciones no es una prueba completa de que se pueda mallar |
| Las salvaguardas del refinamiento rechazaron inserciones | Revisar los detalles estrechos y los ángulos restringidos; forzar más inserciones no es automáticamente un remedio válido |
| Presupuesto de cola o de nodos alcanzado | Revisar qué objetivos siguen sin cumplirse y si se justifica más trabajo o un cambio de geometría |
| Región adicional inesperada dentro de una carcasa | Comprobar la distinción entre una región de material encerrada y un hueco deseado |
| Más nodos tras cambiar solo el orden de los elementos | Comprobar el recuento de nodos de mitad de arista; la conversión cuadrática añade nodos de interpolación sin otra pasada de refinamiento lineal |
| Los resultados remallados cambian al resolver de nuevo | Comparar por separado el error de interpolación, el error de discretización y la convergencia de la solución física |

No aumente a ciegas la tolerancia de coplanaridad para que pase un caso que
falla. Cambia las clasificaciones geométricas y puede borrar distinciones que el
modelo necesita. Del mismo modo, reducir solo la escala mínima de división puede
prolongar las subdivisiones repetidas sin recuperar la restricción que falta.

---

## 6. Interfaz de la biblioteca

### 6.1 Clases, valores predeterminados y alcance de las opciones

`range-element-lib` depende de `range-base-lib` y Qt, y opera con datos de malla
sencillos. No depende de `RModel` ni de la sesión de la aplicación. La
conversión hacia y desde un modelo de la aplicación pertenece a
`RModelTetraMesh` en `range-model-lib`.

| Clase | Responsabilidad |
|---|---|
| `RTetraMesher` | Proceso de generación completo |
| `RTetraMeshData` | Nodos, aristas, triángulos, tetraedros, marcadores y vecinos |
| `RTetraMeshOptions` | Controles de generación, refinamiento e informes |
| `RGeometricPredicates` | Signos robustos de orientación y de posición en la esfera |
| `RDelaunayTetrahedralizer` | Tetraedralización inicial de los puntos |
| `RTetraMesh` | Localización de puntos, cavidades, conectividad y sustituciones locales |
| `RBoundaryRecovery` | Segmentos/facetas prescritos y clasificación de regiones |
| `RTetraMeshRefiner` | Refinamiento de tamaño/forma y salvaguardas de inserción |
| `RTetraMeshOptimizer` | Reparación acotada y mejora de la calidad |
| `RTetraMeshQuality` | Evaluación de la calidad y diagnóstico de restricciones |
| `RTetraMeshStatistics` | Recuentos, rangos e histogramas para el informe detallado |

Estos son los **valores predeterminados directos de la biblioteca**, no una
copia de todos los ajustes de la aplicación:

| Método de `RTetraMeshOptions` | Valor predeterminado | Significado |
|---|---|---|
| `setVerbose(bool)` | `false` | Estadísticas detalladas y salida de perfilado |
| `setReconstruct(bool)` | `false` | Usar los tetraedros de origen para regiones/interfaces |
| `setQualityMesh(bool)` | `true` | Refinamiento y optimización final |
| `setRadiusEdgeRatio(double)` | `2.0` | `R/l_min` máximo solicitado; un valor no positivo desactiva esta prueba de refinamiento |
| `setMinDihedralAngle(double)` | `0 degrees` | Objetivo explícito de ángulo mínimo para el refinamiento; los valores positivos lo activan |
| `setVolumeConstraint(double)` | `0` | Objetivo de volumen máximo; los valores positivos lo activan |
| `setUseSizeFunction(bool)` | `false` | Usar los tamaños positivos suministrados en los nodos de entrada |
| `setTolerance(double)` | `1e-8` | Tolerancia relativa de coplanaridad |
| `setMaxSteinerNodes(unsigned int)` | `0` | Usar el presupuesto interno predeterminado, actualmente 5 000 000 de nodos añadidos |
| `setElementOrder(int)` | `1` | Salida lineal; `2` solicita la conversión con nodos de mitad de arista |
| `setQualityReportPath(string)` | vacío | Archivo de diagnóstico JSON opcional |

Los límites de nodos controlan el trabajo, no el número final exacto de nodos.
Una división del contorno puede requerir más de una inserción antes de que se
vuelva a comprobar un límite de refinamiento; la recuperación y la optimización
también tienen sus propias políticas de trabajo acotado. Los nodos cuadráticos
de mitad de arista se añaden después y no forman parte del presupuesto de
refinamiento de Steiner. La recuperación inicial del contorno tiene su propia
salvaguarda, actualmente el menor valor entre el presupuesto de nodos y
`100*N_input + 100000` nodos añadidos.

### 6.2 Ejemplo - generar y comprobar el cubo unitario

El siguiente ejemplo en C++ usa los mismos ajustes que la primera malla del
tutorial. Las cabeceras y las dependencias de enlace las proporciona el destino
CMake `range-element-lib`. Una aplicación mayor debería gestionar también
`RError` cuando falle la generación.

```cpp
#include <cmath>
#include <iostream>
#include <rel_tetra_mesher.h>

int main()
{
    RTetraMeshData input, output;
    const double nodes[8][3] = {
        {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
        {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
    };
    const int triangles[12][3] = {
        {0,2,1}, {0,3,2}, {4,5,6}, {4,6,7},
        {0,1,5}, {0,5,4}, {1,2,6}, {1,6,5},
        {2,3,7}, {2,7,6}, {3,0,4}, {3,4,7}
    };
    for (const auto &node : nodes)
    {
        input.addNode(node[0], node[1], node[2]);
    }
    for (const auto &triangle : triangles)
    {
        input.addTriangle(triangle[0], triangle[1], triangle[2], 0);
    }

    RTetraMeshOptions options;
    options.setVerbose(true);
    options.setQualityMesh(true);
    options.setRadiusEdgeRatio(1.6);
    options.setMinDihedralAngle(10.0);
    options.setVolumeConstraint(0.01);
    options.setTolerance(1e-10);
    options.setElementOrder(1);
    RTetraMesher::generate(input, options, output);

    double totalVolume = 0.0;
    for (size_t i = 0; i < output.getTetrahedra().size(); i++)
    {
        const double volume = output.findTetrahedronVolume(int(i));
        if (!(volume > 0.0) || !std::isfinite(volume))
        {
            return 1;
        }
        totalVolume += volume;
    }
    std::cout << "Tetrahedra: " << output.getTetrahedra().size()
              << ", total volume: " << totalVolume << '\n';
    return std::fabs(totalVolume - 1.0) < 1e-10 ? 0 : 1;
}
```

Los tetraedros exportados llevan marcadores de región e índices de vecinos. Un
vecino ausente es `RTetraMeshData::noTetrahedron`. Revise los marcadores de
región generados en lugar de confiar en un orden concreto de las celdas o en un
número exacto de tetraedros.

En los datos cuadráticos, la conectividad de los vértices permanece en
`nodeIDs`; los índices adicionales están en `midNodeIDs`, o en `midNodeID` para
una arista. El orden de las aristas del tetraedro es
`0-1, 1-2, 2-0, 0-3, 1-3, 2-3`; el del triángulo es `0-1, 1-2, 2-0`. Los nodos
de mitad de arista siguen a los nodos de entrada y de Steiner en la lista de
nodos de salida.

Quien reconstruya datos cuadráticos llamando directamente a la biblioteca debe
proporcionar antes una descripción lineal adecuada con los nodos de vértice. La
envoltura de la aplicación realiza esta conversión; pasar cada nodo medio como
un nuevo vértice independiente es una entrada de mallado distinta.
