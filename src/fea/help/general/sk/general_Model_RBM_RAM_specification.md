# Špecifikácia RBM a RAM súboru modelu

## 1. Prehľad

Tento dokument popisuje dva formáty Range používané na ukladanie modelov konečných prvkov. Oba obsahujú rovnaké hodnoty v rovnakom poradí: súbor `.rbm` je binárny, súbor `.ram` je textový.

Obsah je rovnaký ako vo formáte JSON a význam jednotlivých polí popisuje [Špecifikácia JSON súboru modelu](general_Model_JSON_specification.md). Tento dokument popisuje, ako sú hodnoty uložené.

_Poznámka: Na výmenu modelov s iným softvérom použite formát JSON. Ľahšie sa zapisuje a jeho obsah sa pri otvorení súboru kontroluje._

## 2. Štruktúra

### 2.1 Základné typy

| Typ | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 bajt, 0 alebo 1 | `0` alebo `1` |
| `Int32` | 4 bajty, celé číslo so znamienkom | Desiatkové číslo bez úvodných núl |
| `UInt32` | 4 bajty, celé číslo bez znamienka | Desiatkové číslo bez úvodných núl |
| `Float64` | 8 bajtov, číslo s pohyblivou rádovou čiarkou podľa IEEE 754 | Desiatkové číslo, napr. `0.001` alebo `1e-10` |
| `String` | Počet bajtov typu `UInt32`, za ním text v UTF-8 bez ukončovacej nuly | Text v UTF-8 v dvojitých úvodzovkách |
| `Vector` | 3 hodnoty typu `Float64`: x, y, z | 3 čísla: x, y, z |
| `Version` | 4 hodnoty typu `UInt32`: hlavné číslo, vedľajšie číslo, číslo vydania a 0 | `major.minor.release` |

**Binárne súbory:** Čísla sú uložené v poradí bajtov little-endian. Hodnoty nasledujú za sebou bez výplne a bez oddeľovačov.

**Textové súbory:** Hodnoty sú oddelené bielymi znakmi. Nezáleží na tom, či sú na jednom riadku alebo na samostatných riadkoch. Úvodzovky možno vynechať, ak text nie je prázdny a neobsahuje biele znaky. Text nemôže obsahovať dvojitú úvodzovku, aplikácia ju nahrádza dvoma apostrofmi. Komentáre nie sú podporované.

### 2.2 Rozloženia

Nasledujúce kapitoly uvádzajú hodnoty každého objektu v poradí, v akom sú uložené. Každý riadok obsahuje názov hodnoty, jej typ a prípadne podmienku, za ktorej je hodnota prítomná:

- `Type[]` je zoznam: počet položiek typu `UInt32`, za ním jednotlivé položky.
- `Type[4]` je pevný počet položiek, ich počet sa neukladá.
- `> 1.4.0` označuje hodnotu, ktorá je prítomná iba v súboroch s verziou vyššou ako 1.4.0.

Všetky ostatné hodnoty sú prítomné vždy. Názvy hodnôt sa do súboru neukladajú.

## 3. Hlavička súboru

Každý súbor sa začína hlavičkou:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Pole | Popis |
|-------|-------------|
| version | Verzia formátu súboru, aktuálne `1.5.3` |
| type | 1 - model, 5 - odkaz. Súbory iných typov nie sú modely |
| information | Cesta k cieľovému súboru v odkaze, v modeli prázdna |

**Súbory s odkazom:** Odkaz tvorí iba hlavička. Cesta v `information` je relatívna k priečinku odkazu a namiesto odkazu sa otvorí cieľový súbor. Odkaz môže ukazovať na ďalší odkaz, sleduje sa najviac 32 odkazov. Odkazy sa už nezapisujú. V starších verziách bol súbor modelu odkazom na súbor s naposledy uloženými výsledkami, alebo na `model-00000.rbm`, ak model nemal záznamy.

## 4. Model

Súbor modelu obsahuje jeden objekt Model:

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

Skalárne pole má rovnaké rozloženie ako vektorové pole. Veľkosti jeho bodov sa ukladajú iba vo formáte JSON. Hodnota `selected` určuje, či je model v aplikácii vybraný.

## 5. Sieť

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Súradnice sú v `m`. Na uzly a prvky sa odkazuje ich poradím v zozname, počnúc 0. Typy prvkov a poradie ich uzlov uvádza [Špecifikácia JSON súboru modelu](general_Model_JSON_specification.md).

## 6. Entity

### 6.1 Vlastnosti zobrazenia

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

### 6.2 Bod, čiara, plocha a objem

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

### 6.3 Materiál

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

Materiál je prítomný vždy. Entita bez materiálu má materiál s prázdnym názvom a bez vlastností. V binárnych súboroch do verzie 1.1.0 je `id` číslo typu `Int32`.

### 6.4 Podmienky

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

Entita dostane pri otvorení súboru predvolené gravitačné zrýchlenie a teplotu, ak `environmentConditions` neobsahuje podmienky týchto typov.

## 7. Entity na zobrazenie výsledkov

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

## 8. Úloha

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

## 9. Výsledky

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

Model, ktorý nebol vyriešený, nemá žiadne premenné ani reakcie podpier. Zoznamy susedov môžu byť prázdne, susedia sa potom vypočítajú pri otvorení súboru.

Posledné dve hodnoty boli pridané na koniec súboru bez zmeny verzie. Staršie súbory sa končia hodnotou `volumeNeighbors`.

## 10. Verzie

| Verzia | Pridané hodnoty |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` vektorových a skalárnych polí |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` materiálu je `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` kroku úlohy |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` prúdnice |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Súbory sa vždy zapisujú v aktuálnej verzii. Súbor s novšou verziou, než akú aplikácia podporuje, sa otvorí s upozornením a nemusí sa načítať správne.

## 11. Príklad

Nižšie je oceľový štvorsten, ktorý obsahuje [Špecifikácia JSON súboru modelu](general_Model_JSON_specification.md), ako súbor `.ram`. Hodnoty sú usporiadané do riadkov podľa významu:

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

Odkaz na súbor `model-00000012.ram` uložený v tom istom priečinku:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Implementačné poznámky

**Konzistencia:** Súbor neobsahuje názvy hodnôt ani ich pozície. Chýbajúca alebo nadbytočná hodnota preto spôsobí, že zvyšok súboru sa nedá prečítať. Indexy uzlov, prvkov a entít sa pri otvorení súboru nekontrolujú.

**Presnosť:** Súbor `.rbm` ukladá čísla presne. Do súboru `.ram` aplikácia zapisuje čísla s toľkými číslicami, koľko treba na načítanie rovnakého čísla. Staršie verzie zapisovali iba 6 platných číslic.

**Záznamy:** Súbor modelu `model.rbm` je celý model s naposledy uloženými výsledkami. Každý časový krok, vlastný tvar alebo frekvencia časovo závislého, modálneho alebo harmonického riešenia sa ukladá do vlastného súboru, napr. `model-00000012.rbm`. Model bez takého riešenia je jeden súbor. To isté platí pre súbory `.ram`.

**Neznáme typy:** Neznámy identifikátor typu sa nehlási ako chyba. Nahradí sa typom "none", napr. `var-none`.

**Staršie textové súbory:** Staršie verzie aplikácie zapisovali do súborov `.ram` hodnoty typu `Bool` ako znaky s kódmi 0 a 1. Takéto súbory možno stále otvoriť.
