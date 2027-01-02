# Especificación de los archivos RBM y RAM de modelo

## 1. Descripción general

Este documento describe los dos formatos de Range utilizados para guardar modelos de elementos finitos. Ambos contienen los mismos valores en el mismo orden: el archivo `.rbm` es binario y el archivo `.ram` es de texto.

El contenido es el mismo que en el formato JSON y el significado de cada campo se describe en [Especificación del archivo JSON de modelo](general_Model_JSON_specification.md). Este documento describe cómo se guardan los valores.

_Nota: Para intercambiar modelos con otro software utilice el formato JSON. Es más fácil de escribir y su contenido se comprueba al abrir el archivo._

## 2. Estructura

### 2.1 Tipos básicos

| Tipo | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 byte, 0 o 1 | `0` o `1` |
| `Int32` | 4 bytes, entero con signo | Número decimal sin ceros a la izquierda |
| `UInt32` | 4 bytes, entero sin signo | Número decimal sin ceros a la izquierda |
| `Float64` | 8 bytes, número de coma flotante IEEE 754 | Número decimal, p. ej. `0.001` o `1e-10` |
| `String` | Número de bytes como `UInt32` seguido del texto en UTF-8, sin cero final | Texto en UTF-8 entre comillas dobles |
| `Vector` | 3 valores `Float64`: x, y, z | 3 números: x, y, z |
| `Version` | 4 valores `UInt32`: versión mayor, versión menor, revisión y 0 | `major.minor.release` |

**Archivos binarios:** Los números se guardan en orden de bytes little-endian. Los valores van uno tras otro sin relleno ni separadores.

**Archivos de texto:** Los valores se separan con espacios en blanco. No importa si están en una línea o en líneas distintas. Las comillas se pueden omitir si el texto no está vacío y no contiene espacios en blanco. El texto no puede contener comillas dobles, la aplicación las sustituye por dos apóstrofos. No se admiten comentarios.

### 2.2 Disposiciones

Los capítulos siguientes enumeran los valores de cada objeto en el orden en que se guardan. Cada línea contiene el nombre del valor, su tipo y, opcionalmente, la condición bajo la cual el valor está presente:

- `Type[]` es una lista: el número de elementos como `UInt32` seguido de los elementos.
- `Type[4]` es un número fijo de elementos, su cantidad no se guarda.
- `> 1.4.0` marca un valor que solo está presente en archivos con una versión superior a 1.4.0.

Todos los demás valores están siempre presentes. Los nombres de los valores no se guardan en el archivo.

## 3. Encabezado del archivo

Cada archivo comienza con un encabezado:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Campo | Descripción |
|-------|-------------|
| version | Versión del formato de archivo, actualmente `1.5.3` |
| type | 1 - modelo, 5 - enlace. Los archivos de otros tipos no son modelos |
| information | Ruta al archivo de destino en un enlace, vacía en un modelo |

**Archivos de enlace:** Un enlace consta solo del encabezado. La ruta en `information` es relativa a la carpeta del enlace y en lugar del enlace se abre el archivo de destino. Un enlace puede apuntar a otro enlace, se siguen como máximo 32. Los enlaces ya no se escriben. En versiones anteriores el archivo del modelo era un enlace al archivo con los últimos resultados guardados, o a `model-00000.rbm` si el modelo no tenía registros.

## 4. Modelo

El archivo de un modelo contiene un único objeto Model:

```
Model
    header                  FileHeader
    name                    String
    description             String
    nodes                   Node[]
    elements                Element[]
    points                  Point[]
    lines                   Line[]
    surfaces                Surface[]
    volumes                 Volume[]
    vectorFields            VectorField[]
    scalarFields            VectorField[]
    streamLines             StreamLine[]
    cuts                    Cut[]
    isos                    Iso[]
    selected                Bool
    taskTree                Task
    timeSolver              TimeSolver
    matrixSolverCG          MatrixSolver
    matrixSolverGMRES       MatrixSolver            > 0.3.2
    monitoringPoints        MonitoringPoint[]
    setup                   Setup
    results                 Results
```

Un campo escalar tiene la misma disposición que un campo vectorial. Sus tamaños de punto solo se guardan en el formato JSON. El valor `selected` indica si el modelo está seleccionado en la aplicación.

## 5. Malla

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Las coordenadas están en `m`. Los nodos y los elementos se referencian por su posición en la lista, empezando por 0. Los tipos de elementos y el orden de sus nodos se enumeran en [Especificación del archivo JSON de modelo](general_Model_JSON_specification.md).

## 6. Entidades

### 6.1 Propiedades de visualización

```
DisplayData
    selected                Bool
    visible                 Bool
    color                   Int32[4]
    drawWire                Bool
    drawEdges               Bool
    drawNodes               Bool
    drawElementNumbers      Bool
    drawNodeNumbers         Bool
    drawArrowHeads          Bool
    drawEqualArrowLength    Bool
    drawArrowFrom           Bool
    colorByPatch            Bool
    colorByViewFactor       Bool
    variables               DisplayedVariable[]
    drawBoundaryConditions  Bool                    > 1.4.0

DisplayedVariable
    type                    String
    displayType             Int32
```

### 6.2 Punto, línea, superficie y volumen

```
Point
    group                   ElementGroup
    volume                  Float64

Line
    group                   ElementGroup
    crossArea               Float64

Surface
    group                   ElementGroup
    thickness               Float64

Volume
    group                   ElementGroup

ElementGroup
    name                    String
    data                    DisplayData
    elementIDs              UInt32[]
    boundaryConditions      BoundaryCondition[]
    environmentConditions   EnvironmentCondition[]
    initialConditions       InitialCondition[]
    material                Material
```

### 6.3 Material

```
Material
    id                      String
    name                    String
    state                   Int32
    properties              MaterialProperty[]

MaterialProperty
    table                   Table
    keyType                 String
    type                    String

Table
    keyName                 String
    keyUnits                String
    valueName               String
    valueUnits              String
    entries                 TableEntry[]

TableEntry
    key                     Float64
    value                   Float64
```

Siempre hay un material. Una entidad sin material tiene uno con el nombre vacío y sin propiedades. En los archivos binarios hasta la versión 1.1.0, `id` es un número `Int32`.

### 6.4 Condiciones

```
Condition
    name                    String
    components              Component[]
    applyOnPoint            Bool
    applyOnLine             Bool
    applyOnSurface          Bool
    applyOnVolume           Bool
    problemTypeMask         Int32

Component
    table                   Table
    keyType                 String
    type                    String
    enabled                 Bool

BoundaryCondition
    condition               Condition
    type                    String
    optional                Bool
    explicit                Bool
    hasLocalDirection       Bool
    direction               Vector
    explicitLocalDirection  Bool                    > 1.2.0

EnvironmentCondition
    condition               Condition
    type                    String

InitialCondition
    condition               Condition
    type                    String
```

Una entidad recibe la aceleración gravitatoria y la temperatura predeterminadas al abrir el archivo, salvo que `environmentConditions` contenga condiciones de estos tipos.

## 7. Entidades de visualización de resultados

```
VectorField
    name                    String
    data                    DisplayData
    variableType            String
    type3d                  Bool                    > 0.3.3
    elementGroupIDs         UInt32[]

StreamLine
    name                    String
    data                    DisplayData
    variableType            String
    position                Vector
    lineWidth               UInt32                  > 1.5.0

Cut
    name                    String
    data                    DisplayData
    planePosition           Vector
    planeNormal             Vector
    elementGroupIDs         UInt32[]

Iso
    name                    String
    data                    DisplayData
    variableType            String
    variableValue           Float64
    elementGroupIDs         UInt32[]
```

## 8. Problema

```
Task
    problemType             String
    nIterations             UInt32
    cvgValue                Float64                 > 1.3.0
    children                Task[]

TimeSolver
    enabled                 Bool
    timeMarchApproximation  Int32
    times                   Float64[]
    inputNTimeSteps         UInt32
    inputStartTime          Float64
    inputTimeStepSize       Float64
    currentTimeStep         UInt32
    computedTime            Float64
    outputFrequency         UInt32

MatrixSolver
    type                    Int32
    nInnerIterations        UInt32
    nOuterIterations        UInt32
    solverCvgValue          Float64
    outputFrequency         UInt32

MonitoringPoint
    variableType            String
    position                Vector

Setup
    restart                 Bool
    radiationSetup          RadiationSetup
    modalSetup              ModalSetup
    meshSetup               MeshSetup               > 0.3.4
    acousticSetup           AcousticSetup           > 1.2.0
    particleSetup           ParticleSetup           > 1.3.1
    stressSetup             StressSetup             > 1.3.2
    fluidSetup              FluidSetup              > 1.5.1

RadiationSetup
    resolution              Int32
    viewFactorMatrixFile    String

ModalSetup
    method                  Int32
    nIterations             UInt32
    nModesToExtract         UInt32
    convergenceValue        Float64
    mode                    UInt32
    frequency               Float64

MeshSetup
    variables               String[]
    minEdgeLength           Float64
    maxEdgeLength           Float64

AcousticSetup
    analysisType            Int32
    frequencyStart          Float64
    frequencyStep           Float64
    nFrequencies            UInt32
    referencePressure       Float64
    frequencyIndex          UInt32

ParticleSetup
    maximumSaturation       Float64
    diffusionCoefficient    Float64

StressSetup
    transientType           Int32
    hhtAlpha                Float64
    lumpedMass              Bool

FluidSetup
    turbulenceModel         Int32
    turbulenceIntensity     Float64
    interfaceTracking       Bool
```

## 9. Resultados

```
Results
    nNodes                  UInt32
    nElements               UInt32
    variables               Variable[]
    surfaceNeighbors        Neighbors[]
    volumeNeighbors         Neighbors[]
    supportReactions        SupportReaction[]       may be missing
    appliedLoad             Vector                  may be missing

Variable
    type                    String
    applyType               Int32
    name                    String
    units                   String
    vectors                 VariableVector[]
    minDisplayValue         Float64
    maxDisplayValue         Float64
    displayValueRange       Bool
    valueRangeName          String
    scale                   Float64

VariableVector
    name                    String
    units                   String
    values                  Float64[]

Neighbors
    elementIDs              UInt32[]

SupportReaction
    entityType              UInt32
    name                    String
    force                   Vector
```

Un modelo que no se ha resuelto no tiene variables ni reacciones en los apoyos. Las listas de vecinos pueden estar vacías; en ese caso los vecinos se calculan al abrir el archivo.

Los dos últimos valores se añadieron al final del archivo sin cambiar la versión. Los archivos más antiguos terminan con `volumeNeighbors`.

## 10. Versiones

| Versión | Valores añadidos |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` de los campos vectoriales y escalares |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` de un material es un `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` de una tarea |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` de una línea de corriente |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Los archivos se escriben siempre en la versión actual. Un archivo con una versión más reciente que la admitida por la aplicación se abre con una advertencia y es posible que no se lea correctamente.

## 11. Ejemplo

A continuación se muestra el tetraedro de acero de [Especificación del archivo JSON de modelo](general_Model_JSON_specification.md) como archivo `.ram`. Los valores están distribuidos en líneas según su significado:

```
1.5.3 1 ""
"Tetrahedron" ""
4
0 0 0
1 0 0
0 1 0
0 0 1
2
"elem-triangle1" 3 0 2 1
"elem-tetrahedron1" 4 0 1 2 3
0
0
1
"Heated face"
0 1 255 0 0 255 0 0 0 0 0 0 0 1 0 0 0 0
1 0
1
"Temperature" 1
"Time" "s" "Temperature" "K" 1 0 350 "var-time" "var-temperature" 1
1 1 1 1 96 "bc-temperature" 0 1 0 0 0 1 0
0
0
"408bd009-269e-42eb-ac53-d544fab78a4f" "" 0 0
0
1
"Body"
0 1 200 200 200 255 0 0 0 0 0 0 0 1 0 0 0 0
1 1
0
0
0
"f4cf6e16-ebe6-4aba-83f6-9622137c157e" "Steel" 3 4
"Temperature" "K" "Density" "kg/m^3" 1 293.15 7850 "var-temperature" "prop-density"
"Temperature" "K" "Emissivity" "" 1 293.15 0.7 "var-temperature" "prop-emissivity"
"Temperature" "K" "Heat capacity" "J/(kg*K)" 1 293.15 440 "var-temperature" "prop-heat_capacity"
"Temperature" "K" "Thermal conductivity" "W/(m*K)" 1 293.15 50 "var-temperature" "prop-thermal_conductivity"
0
0
0
0
0
0
"" 1 1e-05 1
"prb-heat" 1 1e-05 0
0 0 1 0 1 0 0.001 0 0 1
1 10 1000 1e-10 100
2 10 10 1e-10 100
0
0
200 ""
1 100 10 1e-09 0 0
0 0 0
0 20 20 1 2e-05 0
0 0
0 0 0
0 0.05 0
4 2
0
0
0
0
0 0 0
```

Un enlace al archivo `model-00000012.ram` guardado en la misma carpeta:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Notas de implementación

**Coherencia:** El archivo no contiene los nombres de los valores ni sus posiciones. Por eso, un valor que falte o que sobre hace ilegible el resto del archivo. Los índices de nodos, elementos y entidades no se comprueban al abrir el archivo.

**Precisión:** El archivo `.rbm` guarda los números con exactitud. En el archivo `.ram` la aplicación escribe los números con tantas cifras como sean necesarias para volver a leer el mismo número. Las versiones anteriores escribían solo 6 cifras significativas.

**Registros:** El archivo del modelo `model.rbm` es un modelo completo con los últimos resultados guardados. Cada paso de tiempo, modo o frecuencia de una solución dependiente del tiempo, modal o armónica se guarda en su propio archivo, p. ej. `model-00000012.rbm`. Un modelo sin una solución de este tipo es un solo archivo. Lo mismo se aplica a los archivos `.ram`.

**Tipos desconocidos:** Un identificador de tipo desconocido no se notifica como error. Se sustituye por el tipo "none", p. ej. `var-none`.

**Archivos de texto antiguos:** Las versiones anteriores de la aplicación escribían los valores `Bool` en los archivos `.ram` como caracteres con los códigos 0 y 1. Estos archivos se pueden seguir abriendo.
