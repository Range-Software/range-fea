# Specifikace souboru RBM a RAM modelu

## 1. Přehled

Tento dokument popisuje dva formáty Range používané k ukládání modelů konečných prvků. Oba obsahují stejné hodnoty ve stejném pořadí: soubor `.rbm` je binární, soubor `.ram` je textový.

Obsah je stejný jako ve formátu JSON a význam jednotlivých polí popisuje [Specifikace souboru JSON modelu](general_Model_JSON_specification.md). Tento dokument popisuje, jak jsou hodnoty uloženy.

_Poznámka: K výměně modelů s jiným softwarem použijte formát JSON. Snáze se zapisuje a jeho obsah se při otevření souboru kontroluje._

## 2. Struktura

### 2.1 Základní typy

| Typ | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 bajt, 0 nebo 1 | `0` nebo `1` |
| `Int32` | 4 bajty, celé číslo se znaménkem | Desítkové číslo bez úvodních nul |
| `UInt32` | 4 bajty, celé číslo bez znaménka | Desítkové číslo bez úvodních nul |
| `Float64` | 8 bajtů, číslo s plovoucí řádovou čárkou podle IEEE 754 | Desítkové číslo, např. `0.001` nebo `1e-10` |
| `String` | Počet bajtů typu `UInt32`, za ním text v UTF-8 bez ukončovací nuly | Text v UTF-8 v dvojitých uvozovkách |
| `Vector` | 3 hodnoty typu `Float64`: x, y, z | 3 čísla: x, y, z |
| `Version` | 4 hodnoty typu `UInt32`: hlavní číslo, vedlejší číslo, číslo vydání a 0 | `major.minor.release` |

**Binární soubory:** Čísla jsou uložena v pořadí bajtů little-endian. Hodnoty následují za sebou bez výplně a bez oddělovačů.

**Textové soubory:** Hodnoty jsou odděleny bílými znaky. Nezáleží na tom, zda jsou na jednom řádku nebo na samostatných řádcích. Uvozovky lze vynechat, pokud text není prázdný a neobsahuje bílé znaky. Text nemůže obsahovat dvojitou uvozovku, aplikace ji nahrazuje dvěma apostrofy. Komentáře nejsou podporovány.

### 2.2 Rozložení

Následující kapitoly uvádějí hodnoty každého objektu v pořadí, v jakém jsou uloženy. Každý řádek obsahuje název hodnoty, její typ a případně podmínku, za které je hodnota přítomna:

- `Type[]` je seznam: počet položek typu `UInt32`, za ním jednotlivé položky.
- `Type[4]` je pevný počet položek, jejich počet se neukládá.
- `> 1.4.0` označuje hodnotu, která je přítomna pouze v souborech s verzí vyšší než 1.4.0.

Všechny ostatní hodnoty jsou přítomny vždy. Názvy hodnot se do souboru neukládají.

## 3. Hlavička souboru

Každý soubor začíná hlavičkou:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Pole | Popis |
|-------|-------------|
| version | Verze formátu souboru, aktuálně `1.5.3` |
| type | 1 - model, 5 - odkaz. Soubory jiných typů nejsou modely |
| information | Cesta k cílovému souboru v odkazu, v modelu prázdná |

**Soubory s odkazem:** Odkaz tvoří pouze hlavička. Cesta v `information` je relativní ke složce odkazu a místo odkazu se otevře cílový soubor. Odkaz může ukazovat na další odkaz, sleduje se nejvýše 32 odkazů. Odkazy se již nezapisují. Ve starších verzích byl soubor modelu odkazem na soubor s naposledy uloženými výsledky, nebo na `model-00000.rbm`, pokud model neměl záznamy.

## 4. Model

Soubor modelu obsahuje jeden objekt Model:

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

Skalární pole má stejné rozložení jako vektorové pole. Velikosti jeho bodů se ukládají pouze ve formátu JSON. Hodnota `selected` určuje, zda je model v aplikaci vybrán.

## 5. Síť

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Souřadnice jsou v `m`. Na uzly a prvky se odkazuje jejich pořadím v seznamu, počínaje 0. Typy prvků a pořadí jejich uzlů uvádí [Specifikace souboru JSON modelu](general_Model_JSON_specification.md).

## 6. Entity

### 6.1 Vlastnosti zobrazení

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

### 6.2 Bod, čára, plocha a objem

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

Materiál je přítomen vždy. Entita bez materiálu má materiál s prázdným názvem a bez vlastností. V binárních souborech do verze 1.1.0 je `id` číslo typu `Int32`.

### 6.4 Podmínky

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

Entita dostane při otevření souboru výchozí gravitační zrychlení a teplotu, pokud `environmentConditions` neobsahuje podmínky těchto typů.

## 7. Entity pro zobrazení výsledků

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

Model, který nebyl vyřešen, nemá žádné proměnné ani reakce podpor. Seznamy sousedů mohou být prázdné, sousedé se pak vypočítají při otevření souboru.

Poslední dvě hodnoty byly přidány na konec souboru beze změny verze. Starší soubory končí hodnotou `volumeNeighbors`.

## 10. Verze

| Verze | Přidané hodnoty |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` vektorových a skalárních polí |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` materiálu je `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` kroku úlohy |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` proudnice |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Soubory se vždy zapisují v aktuální verzi. Soubor s novější verzí, než jakou aplikace podporuje, se otevře s upozorněním a nemusí se načíst správně.

## 11. Příklad

Níže je ocelový čtyřstěn, který obsahuje [Specifikace souboru JSON modelu](general_Model_JSON_specification.md), jako soubor `.ram`. Hodnoty jsou uspořádány do řádků podle významu:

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

Odkaz na soubor `model-00000012.ram` uložený ve stejné složce:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Poznámky k implementaci

**Konzistence:** Soubor neobsahuje názvy hodnot ani jejich pozice. Chybějící nebo nadbytečná hodnota proto způsobí, že zbytek souboru nelze přečíst. Indexy uzlů, prvků a entit se při otevření souboru nekontrolují.

**Přesnost:** Soubor `.rbm` ukládá čísla přesně. Do souboru `.ram` aplikace zapisuje čísla s tolika číslicemi, kolik je potřeba k načtení stejného čísla. Starší verze zapisovaly pouze 6 platných číslic.

**Záznamy:** Soubor modelu `model.rbm` je celý model s naposledy uloženými výsledky. Každý časový krok, vlastní tvar nebo frekvence časově závislého, modálního nebo harmonického řešení se ukládá do vlastního souboru, např. `model-00000012.rbm`. Model bez takového řešení je jeden soubor. Totéž platí pro soubory `.ram`.

**Neznámé typy:** Neznámý identifikátor typu se nehlásí jako chyba. Nahradí se typem "none", např. `var-none`.

**Starší textové soubory:** Starší verze aplikace zapisovaly do souborů `.ram` hodnoty typu `Bool` jako znaky s kódy 0 a 1. Takové soubory lze stále otevřít.
