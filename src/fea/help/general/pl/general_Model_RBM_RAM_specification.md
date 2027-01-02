# Specyfikacja plików RBM i RAM modelu

## 1. Przegląd

Ten dokument opisuje dwa formaty Range używane do zapisywania modeli elementów skończonych. Oba zawierają te same wartości w tej samej kolejności: plik `.rbm` jest binarny, plik `.ram` jest tekstowy.

Zawartość jest taka sama jak w formacie JSON, a znaczenie poszczególnych pól opisuje [Specyfikacja pliku JSON modelu](general_Model_JSON_specification.md). Ten dokument opisuje sposób zapisu wartości.

_Uwaga: Do wymiany modeli z innym oprogramowaniem należy używać formatu JSON. Łatwiej go zapisać, a jego zawartość jest sprawdzana podczas otwierania pliku._

## 2. Struktura

### 2.1 Typy podstawowe

| Typ | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 bajt, 0 lub 1 | `0` lub `1` |
| `Int32` | 4 bajty, liczba całkowita ze znakiem | Liczba dziesiętna bez zer wiodących |
| `UInt32` | 4 bajty, liczba całkowita bez znaku | Liczba dziesiętna bez zer wiodących |
| `Float64` | 8 bajtów, liczba zmiennoprzecinkowa IEEE 754 | Liczba dziesiętna, np. `0.001` lub `1e-10` |
| `String` | Liczba bajtów typu `UInt32`, a po niej tekst w UTF-8 bez zera końcowego | Tekst w UTF-8 w podwójnym cudzysłowie |
| `Vector` | 3 wartości `Float64`: x, y, z | 3 liczby: x, y, z |
| `Version` | 4 wartości `UInt32`: numer główny, numer poboczny, numer wydania i 0 | `major.minor.release` |

**Pliki binarne:** Liczby są zapisywane w kolejności bajtów little-endian. Wartości następują po sobie bez wypełnienia i bez separatorów.

**Pliki tekstowe:** Wartości są oddzielone białymi znakami. Nie ma znaczenia, czy znajdują się w jednym wierszu, czy w osobnych wierszach. Cudzysłów można pominąć, jeśli tekst nie jest pusty i nie zawiera białych znaków. Tekst nie może zawierać podwójnego cudzysłowu, aplikacja zastępuje go dwoma apostrofami. Komentarze nie są obsługiwane.

### 2.2 Układy

Kolejne rozdziały podają wartości każdego obiektu w kolejności, w jakiej są zapisane. Każdy wiersz zawiera nazwę wartości, jej typ i ewentualnie warunek, pod którym wartość występuje:

- `Type[]` to lista: liczba pozycji typu `UInt32`, a po niej pozycje.
- `Type[4]` to stała liczba pozycji, ich liczba nie jest zapisywana.
- `> 1.4.0` oznacza wartość, która występuje tylko w plikach o wersji wyższej niż 1.4.0.

Wszystkie pozostałe wartości występują zawsze. Nazwy wartości nie są zapisywane w pliku.

## 3. Nagłówek pliku

Każdy plik zaczyna się od nagłówka:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Pole | Opis |
|-------|-------------|
| version | Wersja formatu pliku, obecnie `1.5.3` |
| type | 1 - model, 5 - odnośnik. Pliki innych typów nie są modelami |
| information | Ścieżka do pliku docelowego w odnośniku, w modelu pusta |

**Pliki odnośników:** Odnośnik składa się wyłącznie z nagłówka. Ścieżka w `information` jest względna wobec folderu odnośnika, a zamiast odnośnika otwierany jest plik docelowy. Odnośnik może wskazywać inny odnośnik, uwzględnianych jest najwyżej 32. Odnośniki nie są już zapisywane. W starszych wersjach plik modelu był odnośnikiem do pliku z ostatnio zapisanymi wynikami albo do `model-00000.rbm`, jeśli model nie miał rekordów.

## 4. Model

Plik modelu zawiera jeden obiekt Model:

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

Pole skalarne ma taki sam układ jak pole wektorowe. Rozmiary jego punktów są zapisywane tylko w formacie JSON. Wartość `selected` określa, czy model jest zaznaczony w aplikacji.

## 5. Siatka

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Współrzędne są w `m`. Do węzłów i elementów odwołuje się przez ich pozycję na liście, począwszy od 0. Typy elementów i kolejność ich węzłów podaje [Specyfikacja pliku JSON modelu](general_Model_JSON_specification.md).

## 6. Encje

### 6.1 Właściwości wyświetlania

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

### 6.2 Punkt, linia, powierzchnia i objętość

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

### 6.3 Materiał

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

Materiał występuje zawsze. Encja bez materiału ma materiał o pustej nazwie i bez właściwości. W plikach binarnych do wersji 1.1.0 `id` jest liczbą `Int32`.

### 6.4 Warunki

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

Encja otrzymuje podczas otwierania pliku domyślne przyspieszenie grawitacyjne i temperaturę, chyba że `environmentConditions` zawiera warunki tych typów.

## 7. Encje do prezentacji wyników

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

## 9. Wyniki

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

Model, który nie został rozwiązany, nie ma zmiennych ani reakcji podporowych. Listy sąsiadów mogą być puste, sąsiedzi są wtedy obliczani podczas otwierania pliku.

Dwie ostatnie wartości dodano na końcu pliku bez zmiany wersji. Starsze pliki kończą się na `volumeNeighbors`.

## 10. Wersje

| Wersja | Dodane wartości |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` pól wektorowych i skalarnych |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` materiału jest typu `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` zadania |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` linii prądu |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Pliki są zawsze zapisywane w bieżącej wersji. Plik o wersji nowszej niż obsługiwana przez aplikację jest otwierany z ostrzeżeniem i może nie zostać poprawnie odczytany.

## 11. Przykład

Poniżej znajduje się stalowy czworościan, który zawiera [Specyfikacja pliku JSON modelu](general_Model_JSON_specification.md), jako plik `.ram`. Wartości są ułożone w wiersze według znaczenia:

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

Odnośnik do pliku `model-00000012.ram` zapisanego w tym samym folderze:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Uwagi dotyczące implementacji

**Spójność:** Plik nie zawiera nazw wartości ani ich położenia. Brakująca lub nadmiarowa wartość sprawia więc, że reszty pliku nie da się odczytać. Indeksy węzłów, elementów i encji nie są sprawdzane podczas otwierania pliku.

**Dokładność:** Plik `.rbm` przechowuje liczby dokładnie. Do pliku `.ram` aplikacja zapisuje liczby z tyloma cyframi, ile potrzeba, aby odczytać tę samą liczbę. Starsze wersje zapisywały tylko 6 cyfr znaczących.

**Rekordy:** Plik modelu `model.rbm` to cały model z ostatnio zapisanymi wynikami. Każdy krok czasowy, postać drgań lub częstotliwość rozwiązania zależnego od czasu, modalnego lub harmonicznego jest zapisywana we własnym pliku, np. `model-00000012.rbm`. Model bez takiego rozwiązania to jeden plik. To samo dotyczy plików `.ram`.

**Nieznane typy:** Nieznany identyfikator typu nie jest zgłaszany jako błąd. Zostaje zastąpiony typem "none", np. `var-none`.

**Starsze pliki tekstowe:** Starsze wersje aplikacji zapisywały wartości `Bool` w plikach `.ram` jako znaki o kodach 0 i 1. Takie pliki nadal można otwierać.
