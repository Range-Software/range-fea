# Spezifikation der Modell-RBM- und RAM-Datei

## 1. Überblick

Dieses Dokument beschreibt die beiden Range-Formate zum Speichern von Finite-Elemente-Modellen. Beide enthalten dieselben Werte in derselben Reihenfolge: Die Datei `.rbm` ist binär, die Datei `.ram` ist eine Textdatei.

Der Inhalt ist derselbe wie im JSON-Format, die Bedeutung der einzelnen Felder ist beschrieben unter [Spezifikation der Modell-JSON-Datei](general_Model_JSON_specification.md). Dieses Dokument beschreibt, wie die Werte gespeichert werden.

_Hinweis: Verwenden Sie zum Austausch von Modellen mit anderer Software das JSON-Format. Es ist einfacher zu schreiben und sein Inhalt wird beim Öffnen der Datei geprüft._

## 2. Aufbau

### 2.1 Grundtypen

| Typ | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 Byte, 0 oder 1 | `0` oder `1` |
| `Int32` | 4 Bytes, Ganzzahl mit Vorzeichen | Dezimalzahl ohne führende Nullen |
| `UInt32` | 4 Bytes, Ganzzahl ohne Vorzeichen | Dezimalzahl ohne führende Nullen |
| `Float64` | 8 Bytes, Gleitkommazahl nach IEEE 754 | Dezimalzahl, z. B. `0.001` oder `1e-10` |
| `String` | Anzahl der Bytes als `UInt32`, danach der Text in UTF-8 ohne abschließende Null | Text in UTF-8 in doppelten Anführungszeichen |
| `Vector` | 3 Werte vom Typ `Float64`: x, y, z | 3 Zahlen: x, y, z |
| `Version` | 4 Werte vom Typ `UInt32`: Hauptversion, Nebenversion, Release und 0 | `major.minor.release` |

**Binärdateien:** Zahlen werden in der Bytereihenfolge Little-Endian gespeichert. Die Werte folgen ohne Füllbytes und ohne Trennzeichen aufeinander.

**Textdateien:** Werte werden durch Leerraum getrennt. Ob sie in einer Zeile oder in getrennten Zeilen stehen, ist unerheblich. Die Anführungszeichen können entfallen, wenn der Text nicht leer ist und keinen Leerraum enthält. Der Text darf kein doppeltes Anführungszeichen enthalten, die Anwendung ersetzt es durch zwei Apostrophe. Kommentare werden nicht unterstützt.

### 2.2 Anordnungen

Die folgenden Kapitel führen die Werte jedes Objekts in der Reihenfolge auf, in der sie gespeichert sind. Jede Zeile enthält den Namen des Wertes, seinen Typ und gegebenenfalls die Bedingung, unter der der Wert vorhanden ist:

- `Type[]` ist eine Liste: die Anzahl der Einträge als `UInt32`, danach die Einträge.
- `Type[4]` ist eine feste Anzahl von Einträgen, die Anzahl wird nicht gespeichert.
- `> 1.4.0` kennzeichnet einen Wert, der nur in Dateien mit einer höheren Version als 1.4.0 vorhanden ist.

Alle anderen Werte sind immer vorhanden. Die Namen der Werte werden nicht in der Datei gespeichert.

## 3. Dateikopf

Jede Datei beginnt mit einem Kopf:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Feld | Beschreibung |
|-------|-------------|
| version | Version des Dateiformats, derzeit `1.5.3` |
| type | 1 - Modell, 5 - Verknüpfung. Dateien anderer Typen sind keine Modelle |
| information | Pfad zur Zieldatei in einer Verknüpfung, in einem Modell leer |

**Verknüpfungsdateien:** Eine Verknüpfung besteht nur aus dem Kopf. Der Pfad in `information` ist relativ zum Ordner der Verknüpfung, anstelle der Verknüpfung wird die Zieldatei geöffnet. Eine Verknüpfung kann auf eine weitere Verknüpfung zeigen, höchstens 32 davon werden verfolgt. Verknüpfungen werden nicht mehr geschrieben. In älteren Versionen war die Modelldatei eine Verknüpfung zur Datei mit den zuletzt gespeicherten Ergebnissen oder zu `model-00000.rbm`, wenn das Modell keine Datensätze hatte.

## 4. Modell

Die Datei eines Modells enthält ein einziges Model-Objekt:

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

Ein Skalarfeld ist genauso angeordnet wie ein Vektorfeld. Seine Punktgrößen werden nur im JSON-Format gespeichert. Der Wert `selected` gibt an, ob das Modell in der Anwendung ausgewählt ist.

## 5. Netz

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Koordinaten sind in `m`. Knoten und Elemente werden über ihre Position in der Liste referenziert, beginnend bei 0. Die Elementtypen und die Reihenfolge ihrer Knoten sind aufgeführt unter [Spezifikation der Modell-JSON-Datei](general_Model_JSON_specification.md).

## 6. Entitäten

### 6.1 Anzeigeeigenschaften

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

### 6.2 Punkt, Linie, Fläche und Volumen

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

Ein Material ist immer vorhanden. Eine Entität ohne Material hat eines mit leerem Namen und ohne Eigenschaften. In Binärdateien bis Version 1.1.0 ist `id` eine Zahl vom Typ `Int32`.

### 6.4 Bedingungen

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

Eine Entität erhält beim Öffnen der Datei die Standardwerte für Erdbeschleunigung und Temperatur, sofern `environmentConditions` keine Bedingungen dieser Typen enthält.

## 7. Entitäten zur Ergebnisdarstellung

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

## 9. Ergebnisse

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

Ein Modell, das nicht gelöst wurde, hat keine Variablen und keine Auflagerreaktionen. Die Listen der Nachbarn können leer sein, die Nachbarn werden dann beim Öffnen der Datei berechnet.

Die letzten beiden Werte wurden ohne Änderung der Version am Ende der Datei hinzugefügt. Ältere Dateien enden mit `volumeNeighbors`.

## 10. Versionen

| Version | Hinzugefügte Werte |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` von Vektor- und Skalarfeldern |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` eines Materials ist ein `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` einer Aufgabe |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` einer Stromlinie |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Dateien werden immer in der aktuellen Version geschrieben. Eine Datei mit einer neueren Version, als die Anwendung unterstützt, wird mit einer Warnung geöffnet und möglicherweise nicht korrekt gelesen.

## 11. Beispiel

Unten steht das Stahltetraeder aus [Spezifikation der Modell-JSON-Datei](general_Model_JSON_specification.md) als `.ram`-Datei. Die Werte sind nach ihrer Bedeutung in Zeilen angeordnet:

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

Eine Verknüpfung zur Datei `model-00000012.ram` im selben Ordner:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Hinweise zur Implementierung

**Konsistenz:** Die Datei enthält weder die Namen der Werte noch ihre Positionen. Ein fehlender oder überzähliger Wert macht daher den Rest der Datei unlesbar. Indizes von Knoten, Elementen und Entitäten werden beim Öffnen der Datei nicht geprüft.

**Genauigkeit:** Die Datei `.rbm` speichert Zahlen exakt. In die Datei `.ram` schreibt die Anwendung Zahlen mit so vielen Stellen, wie nötig sind, um dieselbe Zahl wieder zu lesen. Ältere Versionen schrieben nur 6 signifikante Stellen.

**Datensätze:** Die Modelldatei `model.rbm` ist ein vollständiges Modell mit den zuletzt gespeicherten Ergebnissen. Jeder Zeitschritt, jede Mode oder Frequenz einer zeitabhängigen, modalen oder harmonischen Lösung wird in einer eigenen Datei gespeichert, z. B. `model-00000012.rbm`. Ein Modell ohne eine solche Lösung ist eine einzige Datei. Dasselbe gilt für `.ram`-Dateien.

**Unbekannte Typen:** Ein unbekannter Typbezeichner wird nicht als Fehler gemeldet. Er wird durch den Typ "none" ersetzt, z. B. `var-none`.

**Ältere Textdateien:** Ältere Versionen der Anwendung schrieben Werte vom Typ `Bool` als Zeichen mit den Codes 0 und 1 in `.ram`-Dateien. Solche Dateien können weiterhin geöffnet werden.
