# Electrostática y magnetostática

Este tutorial muestra el flujo de trabajo completo de un análisis de **Electro-statics** (electrostática) y **Magneto-statics** (magnetostática), desde un modelo vacío hasta un informe: una barra de cobre se conecta a una tensión pequeña, se calcula la corriente que circula por ella y se evalúa el campo magnético de esa corriente.

Los dos tipos de problema siempre trabajan en pareja. **Electro-statics** calcula el potencial eléctrico, el campo eléctrico, la densidad de corriente y el calor de Joule. **Magneto-statics** toma la densidad de corriente y evalúa, con la ley de Biot-Savart, el campo magnético que produce. El orden es importante, por lo que la tarea de electrostática siempre se resuelve primero.

Los pasos son:

1. Crear una geometría
2. Configurar un problema
3. Resolver el problema
4. Analizar los resultados
5. Crear un informe

La barra mide `0,1` `[m]` de largo y tiene una sección cuadrada de `0,01` `[m]` por `0,01` `[m]`. Con estas dimensiones es fácil seguir los cálculos manuales del final de la configuración.

_Nota: los campos numéricos usan el separador decimal de su sistema, p. ej. `0,01` en lugar de `0.01` en un sistema con coma decimal. Las capturas de pantalla de este tutorial se tomaron en un sistema de ese tipo._

## 1. Crear una geometría

### 1.1 Crear un modelo nuevo

**Menú:** _Archivo -> Nuevo modelo_

Introduzca **Bar** como nombre del modelo (la descripción es opcional) y haga clic en **Aceptar**.

![Nuevo modelo](image-EM-New_model.png)

Como el modelo recién creado no tiene ningún problema asignado, aparece el diálogo **Seleccionar problema**. Haga clic en **Omitir por ahora**; el problema se selecciona en el [paso 2](#2-configurar-un-problema), cuando la geometría esté lista.

### 1.2 Dibujar la barra

**Menú:** _Geometría -> Dibujar -> Dibujar hexaedro_

El panel **Dibujar objeto** se muestra en el lado derecho de la ventana principal. Establezca los valores de modo que la barra quede a lo largo del eje X:

| Propiedad | Valor |
|---|---|
| Posición | 0;0;0 |
| Tamaño X | 0,1 |
| Tamaño Y | 0,01 |
| Tamaño Z | 0,01 |
| Divisiones X | 10 |
| Divisiones Y | 1 |
| Divisiones Z | 1 |

Para cambiar un valor, haga doble clic en él, escriba el nuevo y pulse _Intro_. Deje marcada la opción **Fusionar nodos cercanos**, haga clic en **Aceptar** y responda **Sí** a la pregunta **¿Dibujar los objetos?**.

![Dibujar hexaedro](image-EM-Draw_hexahedron.png)

La barra se añade al modelo como una única entidad de **superficie** formada por elementos cuadriláteros. Las dimensiones de la barra se muestran en el área 3D.

### 1.3 Marcar las caras

Las condiciones de contorno solo pueden asignarse a entidades y, en este momento, todas las caras de la barra pertenecen a la misma entidad de **superficie**. Divídala en superficies lógicas mediante el **marcado**:

**Menú:** _Geometría -> Superficie -> Marcar superficie_

No hay nada seleccionado, por lo que aparece preseleccionada la opción **Marcar automáticamente todas las entidades**. Mantenga el **Ángulo de separación** de `45` y haga clic en **Aceptar**. Las caras se agrupan según su ángulo, lo que da una entidad para cada una de las seis caras de la barra.

![Marcar superficie](image-EM-Mark_surface_dialog.png)

Expanda el grupo **Superficies** en el **árbol del modelo**. Las cuatro caras largas (de **Surface 1** a **Surface 4**) constan de diez elementos cada una, y las dos caras de los extremos (**Surface 5** y **Surface 6**), de un solo elemento. Las caras de los extremos son las que llevarán el potencial eléctrico, así que cámbieles el nombre haciendo doble clic en él en el **árbol del modelo**:

- **Surface 6**, la cara en `x = 0`, a **Ground**
- **Surface 5**, la cara en `x = 0.1`, a **Supply**

_Nota: si no está seguro de qué cara es, seleccione una entidad en el **árbol del modelo** para verla resaltada en el área 3D. Cuál es cuál no importa para el resultado; solo depende de ello el signo del sentido de la corriente._

### 1.4 Generar la malla de volumen

Ambos tipos de problema se resuelven sobre una malla de volumen.

**Menú:** _Geometría -> Volumen -> Generar malla tetraédrica_

Los valores predefinidos del diálogo **Generar malla 3D** (el generador de mallas **Range**, elementos **lineales** y un **Volumen máximo del elemento** de `1e-08` `[m^3]`) son suficientes. Haga clic en **Aceptar**.

![Generar malla 3D](image-EM-Generate_mesh_dialog.png)

Cuando termina el mallado, aparece en el **árbol del modelo** un nuevo grupo **Volúmenes** con **Volume 1**. Con los valores predefinidos, el volumen consta de 1693 tetraedros y 517 nodos. El mensaje sobre los elementos casi planos en **Salida de la aplicación** es una advertencia de calidad del generador de mallas y puede ignorarse en esta barra sencilla.

### 1.5 Guardar el modelo

**Menú:** _Archivo -> Guardar modelo_

El diálogo **Guardar modelo** propone el nombre de archivo **Bar.json** y la carpeta **data**. Haga clic en **Guardar** para aceptar.

## 2. Configurar un problema

### 2.1 Seleccionar los tipos de problema

**Menú:** _Problema -> Seleccionar problema_ (o el botón **Seleccionar problema** de la barra de herramientas o del panel derecho)

Haga clic en el mosaico **Magneto-statics**. El mosaico **Electro-statics** se marca automáticamente y aparece como **Requerido**, porque el campo magnético se calcula a partir de la densidad de corriente, que solo produce la tarea de electrostática. El **Orden de resolución** mostrado debajo de los mosaicos es **Electro-statics -> Magneto-statics**. **Modal analysis** aparece marcado como **Incompatible**. Haga clic en **Aceptar**.

![Seleccionar problema](image-EM-Select_problem.png)

Ninguno de los dos tipos de problema tiene solver temporal, por lo que no hay nada que configurar en la pestaña **Problema**.

### 2.2 Asignar el material

Todas las entidades del modelo deben tener un material asignado, tanto las superficies como el volumen. De lo contrario, el solver se niega a iniciarse con el error **La entidad ... no tiene ningún material asignado.**

1. En el **árbol del modelo** haga clic en **Surface 1** y después haga clic con _Mayús_ en **Volume 1** para seleccionar todas las entidades.
2. Abra la pestaña **Material** en el lado derecho de la ventana principal.
3. Marque **Copper** (cobre).

![Material](image-EM-Material.png)

Seleccione **Copper** en la lista para ver sus propiedades. La electrostática necesita tres de ellas:

| Propiedad | Valor para el cobre | Uso |
|---|---|---|
| Relative permittivity (permitividad relativa) | `1` | determina el campo eléctrico |
| Electrical conductivity (conductividad eléctrica) | `5,95948e+07` `[S/m]` | convierte el campo en densidad de corriente |
| Density (densidad) | `8 960` `[kg/m^3]` | debe estar presente, nunca se lee |

La magnetostática no necesita ninguna propiedad del material: trabaja en el vacío y solo toma la densidad de corriente.

### 2.3 Asignar las condiciones de contorno

La única condición de contorno que hace resoluble el problema es **Electric potential** (potencial eléctrico). Un potencial solo está definido salvo una constante aditiva, por lo que debe fijarse al menos uno, y se necesitan dos valores distintos para que circule corriente. Asígnelos a las entidades de **superficie**:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Para cada entidad: selecciónela en el **árbol del modelo**, abra la pestaña **Condiciones de contorno**, marque **Electric potential**, seleccione la condición para mostrar su valor en la parte inferior de la pestaña y después haga doble clic en el valor, escriba el nuevo y haga clic en una zona vacía de la pestaña para confirmarlo. Un potencial recién asignado comienza en `1` `[V]`.

![Condiciones de contorno](image-EM-Boundary_conditions.png)

No asigne ninguna **Charge density** (densidad de carga). Un conductor con potenciales fijados en los extremos no tiene carga espacial, y el potencial es entonces una línea recta entre ambos extremos.

La magnetostática no tiene condiciones de contorno, iniciales ni de entorno propias. Las condiciones **Electric potential** y **Charge density** de la lista pertenecen a la tarea de electrostática y llegan al campo magnético a través de la densidad de corriente.

### 2.4 Predecir el resultado

Antes de resolver, calcule lo que debería indicar el solver. Los números se deducen de la ley de Ohm para una barra uniforme de longitud `L` = 0,1 `[m]` y sección `A` = 1e-4 `[m^2]` sometida a una diferencia de potencial `U` = 0,01 `[V]`, con la conductividad del cobre `sigma` = 5,95948e7 `[S/m]`:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

Cerca de la superficie, en el centro de una cara larga, la densidad de flujo magnético es del orden del valor de un conductor redondo de radio `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Como la sección es cuadrada y no redonda, el valor calculado es algo menor.

La corriente es grande porque una barra maciza de cobre es un conductor excelente y `0,01` `[V]` entre sus extremos es prácticamente un cortocircuito. Un modelo electrostático calcula sin problemas situaciones que destruirían la pieza real.

## 3. Resolver el problema

**Menú:** _Solución -> Iniciar solver_

El modelo debe estar guardado antes de que el solver pueda iniciarse. Un modelo que ya se guardó antes se guarda de nuevo automáticamente. A continuación aparece el diálogo **Iniciar solver**.

![Iniciar solver](image-EM-Start_solver.png)

El diálogo muestra tres advertencias: **Electro-statics: No hay ninguna condición de contorno implícita asignada.**, **Magneto-statics: No hay ninguna condición de contorno explícita asignada.** y **Magneto-statics: No hay ninguna condición de contorno implícita asignada.** Son esperables con esta configuración: solo se usan potenciales explícitos y la magnetostática no necesita ninguna condición de contorno. Haga clic en **Aceptar** para iniciar el solver.

El solver se ejecuta en segundo plano y su salida se muestra en la pestaña **Salida del proceso**, debajo del área 3D. Las dos tareas se resuelven una tras otra: primero la de electrostática, que imprime las estadísticas del potencial eléctrico, el campo eléctrico, la densidad de corriente, la energía eléctrica, la resistividad eléctrica y el calor de Joule, y después la de magnetostática, que evalúa la integral de Biot-Savart de las 1693 celdas que transportan corriente en los 517 nodos e imprime las estadísticas del campo magnético. El cálculo ha terminado cuando la salida acaba con **SOLVER - END**; con esta malla tarda menos de un segundo.

![Salida del proceso](image-EM-Process_output.png)

Los valores impresos por la tarea de electrostática son los predichos en el paso 2.4: la mediana del campo eléctrico es `0,1` `[V/m]`, la densidad de corriente `5,95948e+06` `[A/m^2]`, la resistividad eléctrica `1,678e-08` `[V*m/A]` y el calor de Joule `595948` `[W/m^3]`. El mínimo de estas variables de elemento es `0`, porque los elementos de superficie de una superficie con espesor cero no transportan corriente. El máximo del campo magnético es `0,0205` `[T]`.

La salida del último cálculo puede consultarse más tarde con **Menú:** _Informe -> Archivo de registro del solver_.

Si **Magnetic field** (campo magnético) resulta cero y el registro advierte de que ningún elemento transporta corriente, compruebe que los dos potenciales son distintos y que el material tiene conductividad eléctrica.

## 4. Analizar los resultados

Los resultados se aplican en la pestaña **Resultados** a las entidades seleccionadas en el **árbol del modelo**. Vuelva a la pestaña **Modelo** debajo del área 3D, desmarque **Superficies**, marque **Volúmenes** y seleccione **Volume 1**. Abra la pestaña **Resultados**. El menú desplegable superior enumera las variables calculadas:

- **Electric potential - Escalar** (potencial eléctrico)
- **Electric field - Vector [3]** (campo eléctrico)
- **Current density - Vector [3]** (densidad de corriente)
- **Electric energy - Escalar** (energía eléctrica)
- **Electrical resistivity - Escalar** (resistividad eléctrica)
- **Joule heat - Escalar** (calor de Joule)
- **Magnetic field - Vector [3]** (campo magnético)

Cada variable conserva sus propios ajustes de visualización, así que marque **Mapa de colores** y **Mostrar leyenda** para cada variable que desee ver y desmarque **Mostrar leyenda** al cambiar a otra variable para evitar varias leyendas en el área 3D.

### 4.1 Potencial eléctrico

Seleccione **Electric potential - Escalar** y marque **Mapa de colores** y **Mostrar leyenda**.

El potencial disminuye linealmente desde `10` `[mV]` en el extremo **Supply** hasta `0` en el extremo **Ground**, con planos equipotenciales perpendiculares al eje de la barra. Cualquier curvatura en esta barra uniforme significaría que la malla no está conectada como se espera.

![Potencial eléctrico](image-EM-Electric_potential.png)

### 4.2 Campo eléctrico, densidad de corriente, resistividad y calor de Joule

Seleccione las demás variables de la misma manera. **Electric field** y **Current density** son variables vectoriales calculadas en los elementos, por lo que cada elemento se dibuja con un solo color. Ambas son densidades y no dependen del tamaño del elemento, de modo que el rango de colores llega hasta `0,1` `[V/m]` y `5,95948e+06` `[A/m^2]`, como se predijo en el paso 2.4. La barra aparece coloreada uniformemente, ya que la corriente circula de manera uniforme por su sección.

**Electrical resistivity** es la comprobación más rápida de que el material ha llegado a los elementos. Vale `1/5,95948e7` = `1,678e-8` `[V*m/A]` en todos los elementos, independientemente del campo. **Joule heat** es la densidad de disipación `sigma * E^2` = `5,95948e5` `[W/m^3]`; multiplicada por el volumen de la barra (`1e-5` `[m^3]`) da los `5,96` `[W]` del paso 2.4. Para usarla en un análisis térmico, añada **Heat transfer** después de **Electro-statics** en el diálogo **Seleccionar problema**; consulte el tutorial **Multifísica**.

### 4.3 Campo magnético

Seleccione **Magnetic field - Vector [3]**. Se almacena en los nodos, por lo que cada nodo tiene un valor y el dibujo es suave. Marque **Mapa de colores** y **Mostrar leyenda**. El rango de colores va aproximadamente de `3,6e-8` `[T]` a `0,0205` `[T]`.

![Campo magnético](image-EM-Magnetic_field.png)

Qué cabe esperar:

- El campo **circula alrededor de la barra**, perpendicular a la corriente, en el sentido de la regla de la mano derecha.
- Es **cero en el eje** (azul en el centro de las caras de los extremos) y crece hacia la superficie, donde es máximo, a lo largo del centro de las caras largas.
- Es **más débil cerca de los extremos** de la barra que en el centro. El modelo solo contiene la propia barra, así que la corriente aparece en un extremo y desaparece en el otro; faltan los cables de alimentación que cerrarían el circuito. El resultado es únicamente el campo del conductor modelado.
- El valor máximo, `20,5` `[mT]`, es aproximadamente un 15 % inferior a los `24` `[mT]` estimados para un conductor redondo en el paso 2.4, porque la sección cuadrada sitúa gran parte de la corriente más lejos de la superficie que una redonda.

### 4.4 Campo vectorial

Un campo vectorial dibuja una variable vectorial como flechas, lo que muestra la circulación del campo magnético.

**Menú:** _Geometría -> Campo vectorial -> Crear campo vectorial_

En el **Editor de campos vectoriales** seleccione **Volume 1** en la lista **Modelo** y **Magnetic field** en la lista **Variables** (contiene las variables vectoriales de la entidad: **Electric field**, **Current density** y **Magnetic field**), deje marcado **Campo vectorial 3D** y haga clic en **Aceptar**.

![Crear campo vectorial](image-EM-Create_vector_field.png)

El campo vectorial se añade al **árbol del modelo** en **Campos vectoriales**. Desmarque **Volúmenes**, marque **Campos vectoriales** y seleccione **Magnetic field**. Marque **Mapa de colores** y **Puntas de flecha** (en **Propiedades de visualización**, debajo del árbol) y, si las flechas son demasiado grandes, reduzca la **Escala de deformación y flechas**.

![Campo vectorial del campo magnético](image-EM-Magnetic_vector_field.png)

Siga los mismos pasos con **Current density** para ver el sentido de la corriente, del extremo **Supply** al extremo **Ground**.

## 5. Crear un informe

Primero ponga el área 3D en el estado que desea publicar, porque el informe contiene una imagen de ella: marque solo **Volúmenes** (desmarque **Campos vectoriales**), seleccione **Volume 1** y muestre la variable que desea presentar, aquí **Magnetic field** con **Mapa de colores** y **Mostrar leyenda**.

**Menú:** _Informe -> Crear informe_

El programa puede crear informes en varios formatos (HTML, Markdown, ODT y PDF), todos marcados de forma predeterminada. Esta vez basta con crear solo un documento **PDF**, así que desmarque todos los formatos excepto **Portable Document Format(PDF)** y haga clic en **Aceptar**.

![Crear informe](image-EM-Create_report.png)

Una vez creado el informe, se muestra el mensaje **Documents have been generated.** (Se han generado los documentos). Ciérrelo haciendo clic en **Aceptar**.

![Informe creado](image-EM-Create_report-done.png)

Los documentos creados no se muestran automáticamente. Para verlos, abra la pestaña **Documentos** en el lado izquierdo de la ventana principal, donde aparecen bajo el nombre del modelo (**Bar**): el informe (**Bar.pdf**) en **Documentos** y la imagen del área 3D usada en el informe (**Bar-00000001.png**) en **Imágenes**. Haga doble clic en el documento que desee ver.

![Árbol de documentos](image-EM-Document_tree.png)

El menú **Informe** ofrece vistas más específicas que pueden usarse junto con el informe: **Estadísticas del modelo**, **Archivo de registro del solver**, **Convergencia del solver** y **Puntos de monitorización**.

## 6. Solución de problemas

| Síntoma | Causa |
|---|---|
| **La entidad ... no tiene ningún material asignado.** al iniciar el solver | debe asignarse un material a todas las entidades, tanto a las superficies como al volumen |
| La solución de electrostática no converge | no hay ninguna condición **Electric potential** asignada |
| Toda la barra está a un mismo potencial | solo se asignó un potencial, o ambos tienen el mismo valor |
| **La entidad tiene asignado un material al que le faltan propiedades requeridas.** | al material le falta la permitividad relativa, la conductividad eléctrica o la densidad |
| El potencial es cero salvo en las caras con valor fijado | la entidad tiene permitividad relativa cero, por lo que no tiene rigidez |
| La resistividad eléctrica es cero en todas partes | la conductividad eléctrica es cero, por lo que no circula corriente |
| El campo magnético es cero en todas partes | no hay densidad de corriente: los potenciales son iguales o el material no tiene conductividad eléctrica |
| **Electro-statics** no puede desmarcarse por sí solo | es lo esperado, **Magneto-statics** lo necesita |
| El campo magnético es más débil en los extremos de la barra | es lo esperado, el recorrido de la corriente está abierto, véase 4.3 |

## 7. Cómo continuar

- Los manuales de teoría **Electrostática** y **Magnetostática** describen las ecuaciones, todos los datos de entrada y las limitaciones de ambos solvers, y muestran cómo se comprueba el campo magnético lejos del conductor.
- El tutorial **Multifísica** encadena **Electro-statics** con **Heat transfer** y **Stress analysis** para mostrar el efecto térmico de la corriente.
- Los valores en un punto pueden leerse con **puntos de monitorización**, que se definen con **Menú:** _Problema -> Definir puntos de monitorización_ y se muestran con **Menú:** _Informe -> Puntos de monitorización_.
- El campo magnético puede mostrarse en el espacio alrededor del conductor mallando una región de aire como entidad de volumen aparte, con un material sin conductividad eléctrica; consulte la sección **Resultados y registros** del manual **Magnetostática**.
