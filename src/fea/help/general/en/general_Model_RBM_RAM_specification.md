# Model RBM and RAM File Specification

## 1. Overview

This document describes the two Range formats used to store finite element models. Both hold the same values in the same order: the `.rbm` file is binary, the `.ram` file is a text file.

The content is the same as in the JSON format and the meaning of the individual fields is described in [Model JSON file specification](general_Model_JSON_specification.md). This document describes how the values are stored.

_Note: To exchange models with other software use the JSON format. It is easier to write and its content is checked when the file is opened._

## 2. Structure

### 2.1 Basic Types

| Type | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 byte, 0 or 1 | `0` or `1` |
| `Int32` | 4 bytes, signed integer | Decimal number without leading zeros |
| `UInt32` | 4 bytes, unsigned integer | Decimal number without leading zeros |
| `Float64` | 8 bytes, IEEE 754 floating point number | Decimal number, e.g. `0.001` or `1e-10` |
| `String` | `UInt32` number of bytes followed by the text in UTF-8, without a terminating zero | Text in UTF-8 enclosed in double quotes |
| `Vector` | 3 `Float64` values: x, y, z | 3 numbers: x, y, z |
| `Version` | 4 `UInt32` values: major, minor, release and 0 | `major.minor.release` |

**Binary files:** Numbers are stored in little-endian byte order. Values follow each other without any padding or separators.

**Text files:** Values are separated by white space. It does not matter whether they are on one line or on separate lines. The quotes can be left out if the text is not empty and contains no white space. The text cannot contain a double quote, the application replaces it with two apostrophes. Comments are not supported.

### 2.2 Layouts

The following chapters list the values of each object in the order in which they are stored. Each line holds the name of the value, its type and optionally the condition under which the value is present:

- `Type[]` is a list: a `UInt32` number of items followed by the items.
- `Type[4]` is a fixed number of items, their number is not stored.
- `> 1.4.0` marks a value which is present only in files with a version higher than 1.4.0.

All other values are always present. Names of the values are not stored in the file.

## 3. File Header

Each file starts with a header:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Field | Description |
|-------|-------------|
| version | Version of the file format, currently `1.5.3` |
| type | 1 - model, 5 - link. Files of other types are not models |
| information | Path to the target file in a link, empty in a model |

**Link files:** A link consists of the header only. The path in `information` is relative to the folder of the link, the target is opened instead of the link. A link may point to another link, at most 32 of them are followed. Links are no longer written. In older versions the model file was a link to the file with the last stored results, or to `model-00000.rbm` if the model had no records.

## 4. Model

The file of a model contains a single Model object:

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

A scalar field has the same layout as a vector field. Its point sizes are stored only in the JSON format. The value `selected` tells whether the model is selected in the application.

## 5. Mesh

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Coordinates are in `m`. Nodes and elements are referenced by their position in the list, starting from 0. Element types and the order of their nodes are listed in [Model JSON file specification](general_Model_JSON_specification.md).

## 6. Entities

### 6.1 Display Data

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

### 6.2 Point, Line, Surface and Volume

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

A material is always present. An entity without a material has one with an empty name and no properties. In binary files up to version 1.1.0 the `id` is an `Int32` number.

### 6.4 Conditions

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

An entity gets the default gravitational acceleration and temperature when the file is opened, unless `environmentConditions` contain conditions of these types.

## 7. Post-Processing Entities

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

## 8. Problem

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

## 9. Results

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

A model which has not been solved has no variables and no support reactions. The lists of neighbors may be empty, neighbors are then calculated when the file is opened.

The last two values were added to the end of the file without a change of the version. Older files end with `volumeNeighbors`.

## 10. Versions

| Version | Added values |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` of vector and scalar fields |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` of a material is a `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` of a task |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` of a stream line |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Files are always written in the current version. A file with a newer version than the application supports is opened with a warning and may not be read correctly.

## 11. Example

Below is the steel tetrahedron from [Model JSON file specification](general_Model_JSON_specification.md) as a `.ram` file. Values are arranged into lines by their meaning:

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

A link to the file `model-00000012.ram` stored in the same folder:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Implementation Notes

**Consistency:** The file contains neither names of the values nor their positions. A missing or an extra value therefore makes the rest of the file unreadable. Indices of nodes, elements and entities are not checked when the file is opened.

**Precision:** The `.rbm` file stores numbers exactly. The application writes numbers into the `.ram` file with as many digits as are needed to read back the same number. Older versions wrote only 6 significant digits.

**Records:** The model file `model.rbm` is a whole model with the last stored results. Each time step, mode or frequency of a time dependent, modal or harmonic solution is stored in its own file, e.g. `model-00000012.rbm`. A model without such solution is a single file. The same applies to `.ram` files.

**Unknown Types:** An unknown type identifier is not reported as an error. It is replaced by the type "none", e.g. `var-none`.

**Older Text Files:** Older versions of the application wrote `Bool` values into `.ram` files as characters with codes 0 and 1. Such files can still be opened.
