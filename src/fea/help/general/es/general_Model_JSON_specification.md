# Especificación del archivo JSON de modelo

## 1. Descripción general

Este documento describe el formato JSON de un modelo. Un objeto JSON contiene un modelo: su malla, sus entidades con materiales y condiciones, la configuración del problema que se resuelve y los resultados calculados.

Los archivos tienen la extensión `.json` y la codificación UTF-8.

_Nota: La aplicación guarda los modelos nuevos en este formato. Los modelos también se pueden guardar en los archivos `.rbm` (binario) y `.ram` (texto), que son más pequeños y se leen más rápido: seleccione "Archivos de modelo de Range" en el cuadro de diálogo de guardado y dé al nombre del archivo la extensión `.rbm` o `.ram`. Un modelo abierto desde un archivo de este tipo se guarda en su formato original._

## 2. Estructura de nivel superior

El archivo JSON contiene un único objeto Model con las siguientes claves:

| Clave | Tipo | Descripción |
|-----|------|-------------|
| name | Cadena | Nombre del modelo |
| description | Cadena | Descripción del modelo |
| nodes | Array | Array de objetos Node, véase [Malla](#4-malla) |
| elements | Array | Array de objetos Element |
| points | Array | Array de objetos Point, véase [Entidades](#5-entidades) |
| lines | Array | Array de objetos Line |
| surfaces | Array | Array de objetos Surface |
| volumes | Array | Array de objetos Volume |
| vectorFields | Array | Array de objetos Vector Field, véase [Entidades de visualización de resultados](#7-entidades-de-visualización-de-resultados) |
| scalarFields | Array | Array de objetos Scalar Field |
| streamLines | Array | Array de objetos Stream Line |
| cuts | Array | Array de objetos Cut |
| isos | Array | Array de objetos Iso |
| data | Objeto | Datos de visualización del modelo con un único campo booleano `selected` |
| problem | Objeto Problem | Configuración del problema, véase [Problema](#8-problema) |
| results | Objeto Results | Resultados calculados, véase [Resultados](#9-resultados) |
| surfaceNeighbors | Array | Vecinos de los elementos de superficie, véase [Vecinos de los elementos](#43-vecinos-de-los-elementos) |
| volumeNeighbors | Array | Vecinos de los elementos de volumen |

El archivo no contiene la versión del formato.

## 3. Convenciones

**Claves opcionales:** Una clave que se omite o que tiene un valor de otro tipo conserva su valor predeterminado. Solo `nodes` y `elements` deben estar siempre presentes. Los campos marcados como obligatorios en las tablas siguientes son aquellos sin los cuales el objeto no se puede usar.

**Índices:** Los nodos, los elementos y las entidades no tienen identificador propio. Se hace referencia a ellos por su posición en el array, empezando por 0.

**Vector:** Un array de exactamente 3 números `[x, y, z]`.

**Números no finitos:** JSON no puede representarlos; se guardan como las cadenas "nan", "inf" y "-inf".

**Números enteros:** Las cantidades y los índices deben ser números enteros no negativos. Si un solo elemento de un array de índices no es válido, se ignora todo el array.

**Unidades:** Todos los valores están en unidades del SI; las coordenadas, en `m`.

**Códigos numéricos:** Algunas opciones se guardan como números, no como nombres. Un código desconocido se ignora y se usa el valor predeterminado.

## 4. Malla

### 4.1 Objeto Node

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| x | Número | Sí | Coordenada X en `m` |
| y | Número | Sí | Coordenada Y en `m` |
| z | Número | Sí | Coordenada Z en `m` |

### 4.2 Objeto Element

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| type | Cadena | Sí | Tipo de elemento, véase la tabla siguiente |
| nodeIDs | Array\<Entero\> | Sí | Índices de los nodos del elemento; su número debe corresponder al tipo de elemento |

| Tipo | Entidad | Nodos | Descripción |
|------|--------|-------|-------------|
| `elem-point` | Punto | 1 | Punto |
| `elem-truss1` | Línea | 2 | Línea lineal |
| `elem-truss2` | Línea | 3 | Línea cuadrática: dos extremos y el punto medio |
| `elem-triangle1` | Superficie | 3 | Triángulo lineal |
| `elem-triangle2` | Superficie | 6 | Triángulo cuadrático: tres vértices y los puntos medios de las aristas 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Superficie | 4 | Cuadrilátero lineal |
| `elem-tetrahedron1` | Volumen | 4 | Tetraedro lineal |
| `elem-tetrahedron2` | Volumen | 10 | Tetraedro cuadrático: cuatro vértices y los puntos medios de las aristas 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Los identificadores `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` y `elem-hexahedron1` están reservados para elementos que no están implementados.

_Nota: El identificador del cuadrilátero lineal se escribe `elem-1uadrilateral1`. Esta grafía forma parte del formato de archivo; `elem-quadrilateral1` no se reconoce._

### 4.3 Vecinos de los elementos

`surfaceNeighbors` y `volumeNeighbors` contienen un array de índices de elementos por cada elemento del modelo, en el orden de `elements`. Los elementos de otras clases tienen un array vacío. Dos elementos son vecinos si comparten una arista (elementos de superficie) o una cara (elementos de volumen).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Ambas claves se pueden omitir; en ese caso, los vecinos se calculan al abrir el archivo. Lo mismo ocurre si las listas no corresponden a los elementos.

## 5. Entidades

### 5.1 Campos comunes

Todas las entidades, incluidas las de visualización de resultados, tienen estos campos:

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| name | Cadena | No | Nombre de la entidad |
| data | Objeto Display Data | No | Propiedades de visualización |

### 5.2 Objetos Point, Line, Surface y Volume

Estas entidades se componen de elementos. Además de los campos comunes, tienen:

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| elementIDs | Array\<Entero\> | Sí | Índices de los elementos que forman la entidad |
| material | Objeto Material | No | Material, véase [Especificación del archivo JSON de material](general_Material_JSON_specification.md) |
| boundaryConditions | Array | No | Array de objetos Boundary Condition |
| initialConditions | Array | No | Array de objetos Initial Condition |
| environmentConditions | Array | No | Array de objetos Environment Condition |

Una entidad tiene como máximo una condición de cada tipo. Si un tipo se repite, se usa la última.

Si se omite `environmentConditions`, la entidad recibe la aceleración de la gravedad y la temperatura predeterminadas. Un array vacío significa que no hay condiciones de entorno.

Cada clase de entidad, excepto el volumen, tiene una propiedad geométrica:

| Entidad | Campo | Tipo | Descripción |
|--------|-------|------|-------------|
| Punto | volume | Número | Volumen del punto en `m^3` |
| Línea | crossArea | Número | Área de la sección transversal de la línea en `m^2` |
| Superficie | thickness | Número | Espesor de la superficie en `m` |

### 5.3 Índice de grupo de entidades

Los campos llamados `elementGroupIDs` hacen referencia a las entidades mediante un índice común. Primero se cuentan todos los puntos y, a continuación, las líneas, las superficies y los volúmenes. En un modelo con 1 punto, 0 líneas y 3 superficies, la primera superficie tiene el índice 1 y el primer volumen, el índice 4.

### 5.4 Objeto Display Data

| Campo | Tipo | Predeterminado | Descripción |
|-------|------|---------|-------------|
| visible | Booleano | false | La entidad se muestra |
| selected | Booleano | false | La entidad está seleccionada |
| color | Array\<Entero\> | aleatorio | Rojo, verde, azul y alfa (0-255), exactamente 4 números |
| drawWire | Booleano | false | Dibujar en alambre |
| drawEdges | Booleano | false | Dibujar las aristas de los elementos |
| drawNodes | Booleano | false | Dibujar los nodos de los elementos |
| drawElementNumbers | Booleano | false | Dibujar los números de los elementos |
| drawNodeNumbers | Booleano | false | Dibujar los números de los nodos |
| drawArrowHeads | Booleano | false | Dibujar las puntas de las flechas |
| drawEqualArrowLength | Booleano | false | Dibujar las flechas con la misma longitud |
| drawArrowFrom | Booleano | true | Las flechas apuntan desde el nodo hacia fuera; de lo contrario, apuntan hacia él |
| drawBoundaryConditions | Booleano | false | Dibujar los símbolos de las condiciones de contorno |
| colorByPatch | Booleano | false | Color según el parche de elementos |
| colorByViewFactor | Booleano | false | Color según el factor de vista |
| variables | Array | vacío | Resultados mostrados en la entidad, objetos con los campos `type` (Cadena, véase [Variables](#11-variables)) y `displayType` (Entero) |

El valor `displayType` es la suma de 1 (color según el valor) y 2 (deformación según el desplazamiento); 0 no muestra nada.

_Nota: Las entidades no son visibles a menos que `visible` tenga el valor true._

## 6. Condiciones

### 6.1 Campos comunes

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| type | Cadena | Sí | Tipo de condición, véanse las tablas siguientes |
| name | Cadena | Sí | Nombre de la condición |
| components | Array | Sí | Array de objetos Component, en el orden indicado en las tablas siguientes |
| problemTypeMask | Entero | Sí | Suma de los códigos de los tipos de problemas a los que se aplica la condición, véase [Tipos de problemas](#10-tipos-de-problemas) |
| applyOnPoint | Booleano | Solo contorno | La condición se puede aplicar a puntos |
| applyOnLine | Booleano | Solo contorno | La condición se puede aplicar a líneas |
| applyOnSurface | Booleano | Solo contorno | La condición se puede aplicar a superficies |
| applyOnVolume | Booleano | Solo contorno | La condición se puede aplicar a volúmenes |

_Nota: Estos campos no se completan a partir del tipo de condición. Todos deben escribirse con los valores indicados en las tablas siguientes._

### 6.2 Objeto Component

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| type | Cadena | Sí | Variable que se prescribe, véase [Variables](#11-variables) |
| keyType | Cadena | No | Magnitud de la que dependen los valores, `var-time` |
| table | Array | Sí | Array de objetos con los campos `key` (tiempo en `s`) y `value` (en las unidades de la variable), al menos uno |
| enabled | Booleano | No | El componente se usa; true si se omite. Se aplica a condiciones con componentes opcionales |
| name | Cadena | No | Nombre del componente; si se omite, se toma de la variable |
| units | Cadena | No | Unidades del componente; si se omiten, se toman de la variable. Los valores no se convierten |

La tabla se evalúa igual que en el archivo de material: una sola entrada es un valor constante, los valores entre dos instantes se interpolan linealmente y fuera de la tabla se usa el valor de la entrada más próxima.

### 6.3 Objeto Boundary Condition

Además de los campos comunes, una condición de contorno tiene:

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| explicit | Booleano | Sí | La condición prescribe el valor de la variable que se resuelve |
| optional | Booleano | Sí | Los componentes se pueden desactivar uno a uno. True solo para `bc-displacement` |
| hasLocalDirection | Booleano | Sí | La condición actúa en una dirección local. True solo para `bc-normal_displacement` y `bc-roller_displacement` |
| explicitLocalDirection | Booleano | No | Usar `direction` en lugar de la dirección dada por la geometría; false si se omite. Los puntos siempre usan `direction` |
| direction | Vector | No | Dirección local, `[0, 0, 1]` si se omite |

La columna **En** indica las entidades a las que se puede aplicar la condición: punto (P), línea (L), superficie (S) y volumen (V).

| Tipo | Nombre | En | explicit | problemTypeMask | Componentes |
|------|------|----|----------|-----------------|------------|
| `bc-absorbing_boundary` | Absorbing boundary | P, L, S | false | 2049 | `var-acoustic_absorption_coefficient` |
| `bc-acoustic_impedance` | Acoustic impedance | P, L, S | false | 1 | `var-acoustic_impedance` |
| `bc-charge_density` | Charge density | P, L, S, V | false | 4 | `var-charge_density` |
| `bc-forced_convection` | Forced convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-velocity` |
| `bc-natural_convection` | Natural convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-thermal_expansion_coefficient` |
| `bc-simple_convection` | Simple convection | S | false | 64 | `var-convection_coefficient`, `var-fluid_temperature` |
| `bc-displacement` | Displacement | P, L, S, V | true | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `bc-normal_displacement` | Normal displacement | S | true | 768 | `var-displacement` |
| `bc-roller_displacement` | Roller displacement | P, L, S | true | 768 | `var-displacement` |
| `bc-electric_potential` | Electric potential | P, L, S, V | true | 4 | `var-electric_potential` |
| `bc-force` | Force | P, L, S | false | 768 | `var-force_x`, `var-force_y`, `var-force_z` |
| `bc-force_ua` | Force (unit area) | S | false | 768 | `var-force_unit_area_x`, `var-force_unit_area_y`, `var-force_unit_area_z` |
| `bc-heat` | Heat | P, L, S, V | false | 96 | `var-heat` |
| `bc-heat_rate_ua` | Heat rate (unit area) | S | false | 96 | `var-heat_rate_area` |
| `bc-heat_rate_uv` | Heat rate (unit volume) | V | false | 96 | `var-heat_rate_volume` |
| `bc-velocity_outflow` | Velocity (inflow) | S | true | 1040 | `var-velocity` |
| `bc-volumetric_flow_rate` | Volumetric flow rate (inflow) | S | true | 1040 | `var-volume_flow_rate` |
| `bc-particle_concentration` | Particle concentration | P, L, S | true | 2 | `var-particle_concentration` |
| `bc-particle_flux` | Particle flux (unit area) | S | false | 2 | `var-particle_flux` |
| `bc-particle_mass_transfer` | Particle mass transfer | S | false | 2 | `var-particle_mass_transfer_coefficient`, `var-particle_ambient_concentration` |
| `bc-particle_rate` | Particle rate | P, L, S, V | false | 2 | `var-particle_rate` |
| `bc-pressure` | Pressure | S | false | 768 | `var-pressure` |
| `bc-pressure_explicit` | Pressure (explicit) | S | true | 1040 | `var-pressure` |
| `bc-pressure_implicit` | Pressure (implicit) | S | false | 16 | `var-pressure` |
| `bc-radiation_boundary` | Radiation boundary | S | false | 128 | `var-radiation_emitter`, `var-radiation_receiver`, `var-patch_area`, `var-patch_size`, `var-separation_angle` |
| `bc-temperature` | Temperature | P, L, S, V | true | 96 | `var-temperature` |
| `bc-velocity` | Velocity | P, L, S | false | 1 | `var-velocity` |
| `bc-velocity_potential` | Velocity potential | P, L, S | true | 1 | `var-potential` |
| `bc-volume_fraction` | Volume fraction (inflow) | S | true | 16 | `var-vof` |
| `bc-wall` | Wall | P, L, S | true | 16 | - |
| `bc-wall_frictionless` | Wall (frictionless) | P, L, S | true | 16 | - |
| `bc-wave_displacement` | Wave displacement | P, L, S, V | true | 2048 | `var-wave_displacement` |
| `bc-weight` | Weight | P, L, S | false | 768 | `var-weight` |

### 6.4 Objeto Initial Condition

Una condición inicial solo tiene los campos comunes.

| Tipo | Nombre | problemTypeMask | Componentes |
|------|------|-----------------|------------|
| `ic-displacement` | Displacement | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `ic-electric_potential` | Electric potential | 4 | `var-electric_potential` |
| `ic-particle_contamination` | Particle concentration | 2 | `var-particle_concentration` |
| `ic-pressure` | Pressure | 1808 | `var-pressure` |
| `ic-structural_velocity` | Structural velocity | 256 | `var-structural_velocity_x`, `var-structural_velocity_y`, `var-structural_velocity_z` |
| `ic-temperature` | Temperature | 224 | `var-temperature` |
| `ic-velocity` | Velocity | 1040 | `var-velocity_x`, `var-velocity_y`, `var-velocity_z` |
| `ic-velocity_potential` | Velocity potential | 1 | `var-potential` |
| `ic-velocity_potential_velocity` | Velocity potential / s | 1 | `var-potential_velocity` |
| `ic-wave_displacement` | Wave displacement | 2048 | `var-wave_displacement` |

### 6.5 Objeto Environment Condition

Una condición de entorno solo tiene los campos comunes.

| Tipo | Nombre | problemTypeMask | Componentes |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entidades de visualización de resultados

Todas tienen los [campos comunes](#51-campos-comunes) de una entidad. El campo `variableType` es un identificador de [Variables](#11-variables); el campo `elementGroupIDs` indica las entidades en las que se dibuja el resultado, véase [Índice de grupo de entidades](#53-índice-de-grupo-de-entidades).

| Objeto | Campo | Tipo | Obligatorio | Descripción |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Cadena | Sí | Variable mostrada |
| Vector Field | elementGroupIDs | Array\<Entero\> | Sí | Entidades en las que se dibuja el campo |
| Vector Field | type3d | Booleano | No | Dibujar flechas tridimensionales; true si se omite |
| Scalar Field | variableType | Cadena | Sí | Variable mostrada |
| Scalar Field | elementGroupIDs | Array\<Entero\> | Sí | Entidades en las que se dibuja el campo |
| Scalar Field | type3d | Booleano | No | Dibujar símbolos tridimensionales; true si se omite |
| Scalar Field | minPointSize | Número | No | Tamaño de punto más pequeño, 0 si se omite |
| Scalar Field | maxPointSize | Número | No | Tamaño de punto más grande, 10 si se omite |
| Stream Line | variableType | Cadena | Sí | Variable vectorial que sigue la línea |
| Stream Line | position | Vector | Sí | Posición inicial en `m` |
| Stream Line | lineWidth | Entero | No | Grosor de la línea en píxeles (1-16), 1 si se omite |
| Cut | plane | Objeto | Sí | Plano de corte con los campos `position` (Vector) y `normal` (Vector) |
| Cut | elementGroupIDs | Array\<Entero\> | Sí | Entidades que se cortan |
| Iso | variableType | Cadena | Sí | Variable a partir de la cual se construye la superficie |
| Iso | variableValue | Número | Sí | Valor de la variable en la superficie |
| Iso | elementGroupIDs | Array\<Entero\> | Sí | Entidades en las que se construye la superficie |

## 8. Problema

### 8.1 Objeto Problem

| Campo | Tipo | Descripción |
|-------|------|-------------|
| taskTree | Objeto Task | Tipos de problemas que se resuelven y su orden |
| timeSolver | Objeto Time Solver | Solución dependiente del tiempo |
| matrixSolvers | Array | Array de objetos Matrix Solver |
| monitoringPoints | Objeto | Objeto con un único campo `points`, un array de objetos Monitoring Point |
| setup | Objeto Setup | Ajustes de cada tipo de problema |

### 8.2 Objeto Task

| Campo | Tipo | Predeterminado | Descripción |
|-------|------|---------|-------------|
| problemType | Cadena | "" | Tipo de problema, véase [Tipos de problemas](#10-tipos-de-problemas). Una cadena vacía es un grupo de tareas |
| children | Array | vacío | Array de objetos Task que se resuelven uno tras otro, solo lo usa un grupo |
| nIterations | Entero | 1 | Número de repeticiones del grupo |
| cvgValue | Número | 1e-5 | Valor de convergencia que termina antes las repeticiones; con 0 se ejecutan todas |

La tarea superior es un grupo y los tipos de problemas son sus elementos secundarios:

```json
"taskTree": {
    "problemType": "",
    "nIterations": 1,
    "children": [
        { "problemType": "prb-heat" },
        { "problemType": "prb-stress" }
    ]
}
```

### 8.3 Objeto Time Solver

| Campo | Tipo | Predeterminado | Descripción |
|-------|------|---------|-------------|
| enabled | Booleano | false | Resolver un problema dependiente del tiempo |
| timeMarchApproximation | Entero | 0 | 0 - diferencia central, 1 - diferencia hacia atrás, 2 - diferencia hacia delante |
| inputStartTime | Número | 0 | Tiempo inicial en `s` |
| inputTimeStepSize | Número | 0.001 | Tamaño del paso de tiempo en `s` |
| inputNTimeSteps | Entero | 1 | Número de pasos de tiempo |
| outputFrequency | Entero | 1 | Los resultados se guardan cada n pasos de tiempo |
| times | Array\<Número\> | un paso | Tiempos de todos los pasos de tiempo en `s` |
| currentTimeStep | Entero | 0 | Índice del paso de tiempo actual en `times` |
| computedTime | Número | 0 | Último tiempo calculado en `s` |

### 8.4 Objeto Matrix Solver

| Campo | Tipo | Predeterminado | Descripción |
|-------|------|---------|-------------|
| type | Entero |  | 1 - gradiente conjugado (CG), 2 - residuo mínimo generalizado (GMRES) |
| nInnerIterations | Entero | 10 (CG), 200 (GMRES) | Número de iteraciones internas |
| nOuterIterations | Entero | 1000 (CG), 10 (GMRES) | Número de iteraciones externas |
| solverCvgValue | Número | 1e-10 | Valor de convergencia |
| outputFrequency | Entero | 100 | La convergencia se escribe cada n iteraciones |

Un objeto sin un `type` válido se ignora. Un solver que no aparece conserva su configuración predeterminada.

### 8.5 Objeto Monitoring Point

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| variableType | Cadena | Sí | Variable monitorizada, véase [Variables](#11-variables) |
| position | Vector | Sí | Posición en `m` |

### 8.6 Objeto Setup

| Objeto | Campo | Tipo | Predeterminado | Descripción |
|--------|-------|------|---------|-------------|
|  | restart | Booleano | false | Continuar a partir de los resultados guardados |
| radiationSetup | resolution | Entero | 200 | Resolución de los factores de vista: 100 - baja, 200 - media, 300 - alta |
| radiationSetup | viewFactorMatrixFile | Cadena | "" | Archivo de la matriz de factores de vista |
| modalSetup | method | Entero | 1 | 0 - modo dominante, 1 - varios modos |
| modalSetup | nIterations | Entero | 100 | Número de iteraciones |
| modalSetup | nModesToExtract | Entero | 10 | Número de modos que se extraen |
| modalSetup | convergenceValue | Número | 1e-9 | Valor de convergencia |
| modalSetup | mode | Entero | 0 | Índice del modo actual |
| modalSetup | frequency | Número | 0 | Frecuencia del modo actual en `Hz` |
| meshSetup | variables | Array\<Cadena\> | vacío | Variables según las cuales se refina la malla |
| meshSetup | minEdgeLength | Número | 0 | Longitud mínima de arista en `m` |
| meshSetup | maxEdgeLength | Número | 0 | Longitud máxima de arista en `m` |
| acousticSetup | analysisType | Entero | 0 | 0 - transitorio, 1 - armónico |
| acousticSetup | frequencyStart | Número | 20 | Primera frecuencia en `Hz` |
| acousticSetup | frequencyStep | Número | 20 | Incremento de frecuencia en `Hz` |
| acousticSetup | nFrequencies | Entero | 1 | Número de frecuencias |
| acousticSetup | referencePressure | Número | 2e-5 | Presión de referencia del nivel de presión sonora en `Pa` |
| acousticSetup | frequencyIndex | Entero | 0 | Índice de la frecuencia actual |
| particleSetup | maximumSaturation | Número | 0 | Concentración máxima posible en `kg/m^3`, 0 significa sin límite |
| particleSetup | diffusionCoefficient | Número | 0 | Coeficiente de difusión en `m^2/s` |
| stressSetup | transientType | Entero | 0 | 0 - dinámico, 1 - cuasiestático |
| stressSetup | hhtAlpha | Número | 0 | Coeficiente de Hilber-Hughes-Taylor de -1/3 a 0 |
| stressSetup | lumpedMass | Booleano | false | Usar la matriz de masa concentrada |
| fluidSetup | turbulenceModel | Entero | 0 | 0 - ninguno (laminar), 1 - cero ecuaciones, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Número | 0.05 | Intensidad de turbulencia en la entrada de 0 a 1, usada por k-epsilon |
| fluidSetup | interfaceTracking | Booleano | false | Seguir la interfaz de dos fluidos |

## 9. Resultados

Un modelo que no se ha resuelto no necesita este objeto.

### 9.1 Objeto Results

| Campo | Tipo | Descripción |
|-------|------|-------------|
| nNodes | Entero | Número de nodos a los que pertenecen los resultados |
| nElements | Entero | Número de elementos a los que pertenecen los resultados |
| variables | Array | Array de objetos Variable |
| supportReactions | Array | Array de objetos Support Reaction |
| appliedLoad | Vector | Carga total aplicada en `N` |

Los tamaños `nNodes` y `nElements` se toman de la malla al abrir el archivo. Una variable cuyo número de valores no corresponde a la malla se elimina.

### 9.2 Objeto Variable

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|----------|-------------|
| type | Cadena | Sí | Tipo de variable, véase [Variables](#11-variables) |
| applyType | Entero | Sí | A qué pertenecen los valores: 1 - nodos, 2 - elementos |
| name | Cadena | Sí | Nombre de la variable |
| units | Cadena | Sí | Unidades de la variable |
| vectors | Array | Sí | Un objeto para un escalar, tres (x, y, z) para un vector |
| data | Objeto | No | Ajustes de visualización de la variable |

Cada objeto de `vectors` tiene los campos `name` (Cadena), `units` (Cadena) y `values` (Array\<Número\>) con un valor por cada nodo o elemento.

El objeto `data` tiene los campos:

| Campo | Tipo | Descripción |
|-------|------|-------------|
| minDisplayValue | Número | Valor mostrado más bajo |
| maxDisplayValue | Número | Valor mostrado más alto |
| displayValueRange | Booleano | Mostrar el rango de valores |
| valueRangeName | Cadena | Nombre del rango de valores |
| scale | Número | Escala de los vectores o de la deformación |

### 9.3 Objeto Support Reaction

| Campo | Tipo | Descripción |
|-------|------|-------------|
| entityType | Entero | Clase de la entidad de apoyo: 1 - punto, 2 - línea, 4 - superficie, 8 - volumen |
| name | Cadena | Nombre de la entidad de apoyo |
| force | Vector | Fuerza de reacción en `N` |

## 10. Tipos de problemas

| Tipo | Nombre | Código |
|------|------|------|
| `prb-acoustics` | Acoustics | 1 |
| `prb-contaminant` | Contaminant dispersion | 2 |
| `prb-electrostatics` | Electro-statics | 4 |
| `prb-magnetostatics` | Magneto-statics | 8 |
| `prb-fluid` | Incompressible viscous flow | 16 |
| `prb-fluid-heat` | Heat transfer in fluids | 32 |
| `prb-heat` | Heat transfer | 64 |
| `prb-radiative_heat` | Radiative heat transfer | 128 |
| `prb-stress` | Stress analysis | 256 |
| `prb-stress-modal` | Modal analysis | 512 |
| `prb-potential` | Flow through porous media | 1024 |
| `prb-wave` | Wave - general | 2048 |
| `prb-mesh` | Mesh reconstruction | 4096 |

_Nota: El problema general de ondas (`prb-wave`) está reservado y la aplicación no lo ofrece._

El código se usa en `problemTypeMask`. Por ejemplo, 96 (32 + 64) representa tanto la transferencia de calor en fluidos como la transferencia de calor.

## 11. Variables

| Tipo | Nombre | Unidades |
|------|------|-------|
| `var-acceleration` | Acceleration | `m/s^2` |
| `var-acceleration_x` | Acceleration in X direction | `m/s^2` |
| `var-acceleration_y` | Acceleration in Y direction | `m/s^2` |
| `var-acceleration_z` | Acceleration in Z direction | `m/s^2` |
| `var-acoustic_absorption_coefficient` | Acoustic absorption coefficient | - |
| `var-acoustic_damping_factor` | Acoustic damping factor | `1/s` |
| `var-acoustic_impedance` | Acoustic impedance | `Pa*s/m` |
| `var-acoustic_intensity` | Acoustic intensity | `W/m^2` |
| `var-acoustic_particle_velocitty` | Acoustic particle velocity | `m/s` |
| `var-acoustic_phase` | Acoustic phase | `Deg` |
| `var-acoustic_pressure` | Acoustic pressure | `Pa` |
| `var-acoustic_sound_pressure_level` | Sound pressure level | `dB` |
| `var-charge_density` | Charge density | `C/m^3` |
| `var-convection_coefficient` | Convection coefficient | `W/(m^2*K)` |
| `var-current_density` | Current density | `A/m^2` |
| `var-current_density_x` | Current density in X direction | `A/m^2` |
| `var-current_density_y` | Current density in Y direction | `A/m^2` |
| `var-current_density_z` | Current density in Z direction | `A/m^2` |
| `var-density` | Density | `kg/m^3` |
| `var-displacement` | Displacement | `m` |
| `var-displacement_x` | Displacement in X direction | `m` |
| `var-displacement_y` | Displacement in Y direction | `m` |
| `var-displacement_z` | Displacement in Z direction | `m` |
| `var-dynamic_viscosity` | Dynamic viscosity | `kg/(m*s)` |
| `var-electric_energy` | Electric energy | `J/m^3` |
| `var-electric_field` | Electric field | `V/m` |
| `var-electric_field_x` | Electric field in X direction | `V/m` |
| `var-electric_field_y` | Electric field in Y direction | `V/m` |
| `var-electric_field_z` | Electric field in Z direction | `V/m` |
| `var-electric_potential` | Electric potential | `V` |
| `var-electrical_conductivity` | Electrical conductivity | `S/m` |
| `var-electrical_resistivity` | Electrical resistivity | `V*m/A` |
| `var-emissivity` | Emissivity | - |
| `var-fluid_temperature` | Fluid temperature | `K` |
| `var-frequency` | Frequency | `Hz` |
| `var-force` | Force | `N` |
| `var-force_x` | Force in X direction | `N` |
| `var-force_y` | Force in Y direction | `N` |
| `var-force_z` | Force in Z direction | `N` |
| `var-force_unit_area` | Force per unit area | `N/m^2` |
| `var-force_unit_area_x` | Force per unit area in X direction | `N/m^2` |
| `var-force_unit_area_y` | Force per unit area in Y direction | `N/m^2` |
| `var-force_unit_area_z` | Force per unit area in Z direction | `N/m^2` |
| `var-g_acceleration` | Gravitational acceleration | `m/s^2` |
| `var-g_acceleration_x` | Gravitational acceleration in X direction | `m/s^2` |
| `var-g_acceleration_y` | Gravitational acceleration in Y direction | `m/s^2` |
| `var-g_acceleration_z` | Gravitational acceleration in Z direction | `m/s^2` |
| `var-heat_capacity` | Heat capacity | `J/(kg*K)` |
| `var-heat` | Heat | `W` |
| `var-heat_flux` | Heat flux | `W/m^2` |
| `var-heat_flux_x` | Heat flux in X direction | `W/m^2` |
| `var-heat_flux_y` | Heat flux in Y direction | `W/m^2` |
| `var-heat_flux_z` | Heat flux in Z direction | `W/m^2` |
| `var-heat_radiation` | Heat - radiation part | `W/m^2` |
| `var-heat_rate_area` | Heat per unit area | `W/m^2` |
| `var-heat_rate_volume` | Heat per unit volume | `W/m^3` |
| `var-heat_transfer_coefficientt` | Heat transfer coefficient | `W/(m^2*K)` |
| `var-hydraulic_diameter` | Hydraulic diameter | `m` |
| `var-iteration` | Iteration | - |
| `var-joule_heat` | Joule heat | `W/m^3` |
| `var-magnetic_field` | Magnetic field | `T` |
| `var-magnetic_field_x` | Magnetic field in X direction | `T` |
| `var-magnetic_field_y` | Magnetic field in Y direction | `T` |
| `var-magnetic_field_z` | Magnetic field in Z direction | `T` |
| `var-mass_flow_rate` | Mass flow rate | `kg/s` |
| `var-mass_flow_rate_x` | Mass flow rate in X direction | `kg/s` |
| `var-mass_flow_rate_y` | Mass flow rate in Y direction | `kg/s` |
| `var-mass_flow_rate_z` | Mass flow rate in Z direction | `kg/s` |
| `var-modulus_of_elasticity` | Modulus of elasticity | `Pa` |
| `var-particle_ambient_concentration` | Ambient particle concentration | `kg/m^3` |
| `var-particle_concentration` | Particle concentration | `kg/m^3` |
| `var-particle_flux` | Particle flux | `kg/(m^2*s)` |
| `var-particle_mass_transfer_coefficient` | Mass transfer coefficient | `m/s` |
| `var-particle_rate` | Particle rate | `kg/(m^3*s)` |
| `var-patch_area` | Patch area | `m^2` |
| `var-patch_size` | Patch size | - |
| `var-permeability_to_fluids` | Permeability to fluids | `m^2` |
| `var-pressure` | Pressure | `Pa` |
| `var-poisson_ratio` | Poisson ratio | - |
| `var-potential` | Potential | - |
| `var-potential_imaginary` | Potential (imaginary part) | - |
| `var-potential_velocity` | Potential / s | `1/s` |
| `var-potential_acceleration` | Potential / s^2 | `1/s^2` |
| `var-radiation_emitter` | Radiation emitter | - |
| `var-radiation_receiver` | Radiation receiver | - |
| `var-rayleigh_mass_damping` | Rayleigh mass damping coefficient | `1/s` |
| `var-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient | `s` |
| `var-relative_permittivity` | Relative permittivity | - |
| `var-relative_saturation` | Relative saturation | - |
| `var-separation_angle` | Separation angle | `Deg` |
| `var-sound_speed` | Speed of sound | `m/s` |
| `var-stress` | Stress | `Pa` |
| `var-stress_x` | Normal stress in X direction | `Pa` |
| `var-stress_y` | Normal stress in Y direction | `Pa` |
| `var-stress_z` | Normal stress in Z direction | `Pa` |
| `var-stress_xy` | Shear stress in XY plane | `Pa` |
| `var-stress_xz` | Shear stress in XZ plane | `Pa` |
| `var-stress_yz` | Shear stress in YZ plane | `Pa` |
| `var-stress_von_mises` | Von Mises stress | `Pa` |
| `var-stress_normal` | Normal stress | `Pa` |
| `var-stress_shear` | Shear stress | `Pa` |
| `var-structural_acceleration` | Structural acceleration | `m/s^2` |
| `var-structural_velocity` | Structural velocity | `m/s` |
| `var-structural_velocity_x` | Structural velocity in X direction | `m/s` |
| `var-structural_velocity_y` | Structural velocity in Y direction | `m/s` |
| `var-structural_velocity_z` | Structural velocity in Z direction | `m/s` |
| `var-temperature` | Temperature | `K` |
| `var-thermal_conductivity` | Thermal conductivity | `W/(m*K)` |
| `var-thermal_expansion_coefficient` | Thermal expansion coefficient | `1/K` |
| `var-time` | Time | `s` |
| `var-turbulent_dissipation_rate` | Turbulent dissipation rate | `m^2/s^3` |
| `var-turbulent_kinetic_energy` | Turbulent kinetic energy | `m^2/s^2` |
| `var-turbulent_viscosity` | Turbulent viscosity | `kg/(m*s)` |
| `var-velocity` | Velocity | `m/s` |
| `var-velocity_x` | Velocity in X direction | `m/s` |
| `var-velocity_y` | Velocity in Y direction | `m/s` |
| `var-velocity_z` | Velocity in Z direction | `m/s` |
| `var-vof` | Volume fraction | `%` |
| `var-volume_flow_rate` | Volumetric flow rate | `m^3/s` |
| `var-wave_displacement` | Wave displacement | - |
| `var-weight` | Weight | `kg` |
| `var-y_plus` | Dimensionless wall distance y+ | `N/A` |
| `var-length` | Length | `m` |
| `var-area` | Area | `m^2` |
| `var-volume` | Volume | `m^3` |

_Nota: Los identificadores `var-acoustic_particle_velocitty` y `var-heat_transfer_coefficientt` forman parte del formato de archivo, incluida su grafía._

## 12. Ejemplo

A continuación se muestra un ejemplo de un tetraedro de acero con una temperatura prescrita en una de sus caras, preparado para un cálculo de transferencia de calor:

```json
{
    "name": "Tetrahedron",
    "nodes": [
        { "x": 0.0, "y": 0.0, "z": 0.0 },
        { "x": 1.0, "y": 0.0, "z": 0.0 },
        { "x": 0.0, "y": 1.0, "z": 0.0 },
        { "x": 0.0, "y": 0.0, "z": 1.0 }
    ],
    "elements": [
        { "type": "elem-triangle1", "nodeIDs": [0, 2, 1] },
        { "type": "elem-tetrahedron1", "nodeIDs": [0, 1, 2, 3] }
    ],
    "surfaces": [
        {
            "name": "Heated face",
            "data": { "visible": true },
            "elementIDs": [0],
            "thickness": 0.0,
            "boundaryConditions": [
                {
                    "type": "bc-temperature",
                    "name": "Temperature",
                    "components": [
                        {
                            "type": "var-temperature",
                            "keyType": "var-time",
                            "table": [ { "key": 0.0, "value": 350.0 } ]
                        }
                    ],
                    "problemTypeMask": 96,
                    "applyOnPoint": true,
                    "applyOnLine": true,
                    "applyOnSurface": true,
                    "applyOnVolume": true,
                    "explicit": true,
                    "optional": false,
                    "hasLocalDirection": false
                }
            ]
        }
    ],
    "volumes": [
        {
            "name": "Body",
            "data": { "visible": true },
            "elementIDs": [1],
            "material": {
                "name": "Steel",
                "state": "3",
                "properties": [
                    { "type": "prop-density", "table": [ { "key": 293.15, "value": 7850 } ] },
                    { "type": "prop-emissivity", "table": [ { "key": 293.15, "value": 0.7 } ] },
                    { "type": "prop-heat_capacity", "table": [ { "key": 293.15, "value": 440 } ] },
                    { "type": "prop-thermal_conductivity", "table": [ { "key": 293.15, "value": 50 } ] }
                ]
            }
        }
    ],
    "problem": {
        "taskTree": {
            "problemType": "",
            "children": [
                { "problemType": "prb-heat" }
            ]
        }
    }
}
```

## 13. Notas de implementación

**Coherencia:** Un archivo se rechaza si un elemento tiene un tipo desconocido o un número incorrecto de nodos, o si `nodeIDs` o `elementIDs` contienen un índice que no existe. Los índices no válidos de `elementGroupIDs` se eliminan. Las entidades solo pueden contener elementos de su propia clase.

**Compresión:** Un archivo con la extensión `.json.gz` es el mismo JSON comprimido con gzip, normalmente a una cuarta parte del tamaño aproximadamente. Se puede descomprimir con herramientas habituales. La aplicación lo escribe cuando *Disposición del archivo JSON* en la *Configuración de la aplicación* es *Comprimida*, o cuando se selecciona "Archivos de modelo JSON comprimidos" en el cuadro de diálogo de guardado.

**Registros:** Cada paso de tiempo, modo o frecuencia de una solución dependiente del tiempo, modal o armónica se guarda en su propio archivo, p. ej. `model-00000012.json`. El archivo del modelo `model.json` es un modelo completo con los resultados del último registro guardado. Un modelo sin una solución de este tipo es un solo archivo.

**Tipos desconocidos:** Salvo en los tipos de elementos, un identificador de tipo desconocido no se notifica como error. Se sustituye por el tipo "none", p. ej., `var-none`.

**Contenido desconocido:** Las claves desconocidas se ignoran y se pierden al guardar el modelo.

**Orden de las claves:** El orden de las claves no es significativo. La biblioteca escribe todas las claves en orden alfabético.
