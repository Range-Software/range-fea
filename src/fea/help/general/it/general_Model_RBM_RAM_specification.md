# Specifica dei file RBM e RAM del modello

## 1. Panoramica

Questo documento descrive i due formati Range utilizzati per salvare i modelli a elementi finiti. Entrambi contengono gli stessi valori nello stesso ordine: il file `.rbm` è binario, il file `.ram` è un file di testo.

Il contenuto è lo stesso del formato JSON e il significato dei singoli campi è descritto in [Specifica del file JSON del modello](general_Model_JSON_specification.md). Questo documento descrive come vengono memorizzati i valori.

_Nota: Per scambiare modelli con altri software utilizzare il formato JSON. È più facile da scrivere e il suo contenuto viene controllato all'apertura del file._

## 2. Struttura

### 2.1 Tipi di base

| Tipo | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 byte, 0 o 1 | `0` o `1` |
| `Int32` | 4 byte, intero con segno | Numero decimale senza zeri iniziali |
| `UInt32` | 4 byte, intero senza segno | Numero decimale senza zeri iniziali |
| `Float64` | 8 byte, numero in virgola mobile IEEE 754 | Numero decimale, ad es. `0.001` o `1e-10` |
| `String` | Numero di byte come `UInt32` seguito dal testo in UTF-8, senza zero finale | Testo in UTF-8 tra virgolette doppie |
| `Vector` | 3 valori `Float64`: x, y, z | 3 numeri: x, y, z |
| `Version` | 4 valori `UInt32`: versione maggiore, versione minore, revisione e 0 | `major.minor.release` |

**File binari:** I numeri sono memorizzati nell'ordine dei byte little-endian. I valori si susseguono senza riempimento né separatori.

**File di testo:** I valori sono separati da spazi bianchi. Non importa se si trovano su una sola riga o su righe separate. Le virgolette possono essere omesse se il testo non è vuoto e non contiene spazi bianchi. Il testo non può contenere virgolette doppie, l'applicazione le sostituisce con due apostrofi. I commenti non sono supportati.

### 2.2 Disposizioni

I capitoli seguenti elencano i valori di ogni oggetto nell'ordine in cui sono memorizzati. Ogni riga contiene il nome del valore, il suo tipo ed eventualmente la condizione in cui il valore è presente:

- `Type[]` è un elenco: il numero di voci come `UInt32` seguito dalle voci.
- `Type[4]` è un numero fisso di voci, il loro numero non viene memorizzato.
- `> 1.4.0` indica un valore presente solo nei file con una versione superiore a 1.4.0.

Tutti gli altri valori sono sempre presenti. I nomi dei valori non sono memorizzati nel file.

## 3. Intestazione del file

Ogni file inizia con un'intestazione:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Campo | Descrizione |
|-------|-------------|
| version | Versione del formato del file, attualmente `1.5.3` |
| type | 1 - modello, 5 - collegamento. I file di altri tipi non sono modelli |
| information | Percorso del file di destinazione in un collegamento, vuoto in un modello |

**File di collegamento:** Un collegamento è costituito dalla sola intestazione. Il percorso in `information` è relativo alla cartella del collegamento e al posto del collegamento viene aperto il file di destinazione. Un collegamento può puntare a un altro collegamento, ne vengono seguiti al massimo 32. I collegamenti non vengono più scritti. Nelle versioni precedenti il file del modello era un collegamento al file con gli ultimi risultati salvati, oppure a `model-00000.rbm` se il modello non aveva record.

## 4. Modello

Il file di un modello contiene un unico oggetto Model:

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

Un campo scalare ha la stessa disposizione di un campo vettoriale. Le sue dimensioni dei punti sono memorizzate solo nel formato JSON. Il valore `selected` indica se il modello è selezionato nell'applicazione.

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

Le coordinate sono in `m`. I nodi e gli elementi sono referenziati dalla loro posizione nell'elenco, a partire da 0. I tipi di elementi e l'ordine dei loro nodi sono elencati in [Specifica del file JSON del modello](general_Model_JSON_specification.md).

## 6. Entità

### 6.1 Proprietà di visualizzazione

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

### 6.2 Punto, linea, superficie e volume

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

### 6.3 Materiale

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

Un materiale è sempre presente. Un'entità senza materiale ne ha uno con nome vuoto e senza proprietà. Nei file binari fino alla versione 1.1.0, `id` è un numero `Int32`.

### 6.4 Condizioni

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

Un'entità riceve l'accelerazione gravitazionale e la temperatura predefinite all'apertura del file, a meno che `environmentConditions` non contenga condizioni di questi tipi.

## 7. Entità di visualizzazione dei risultati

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

## 9. Risultati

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

Un modello che non è stato risolto non ha variabili né reazioni vincolari. Gli elenchi dei vicini possono essere vuoti, i vicini vengono allora calcolati all'apertura del file.

Gli ultimi due valori sono stati aggiunti alla fine del file senza cambiare la versione. I file più vecchi terminano con `volumeNeighbors`.

## 10. Versioni

| Versione | Valori aggiunti |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` dei campi vettoriali e scalari |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` di un materiale è uno `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` di un'attività |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` di una linea di flusso |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

I file vengono sempre scritti nella versione attuale. Un file con una versione più recente di quella supportata dall'applicazione viene aperto con un avviso e potrebbe non essere letto correttamente.

## 11. Esempio

Di seguito è riportato il tetraedro in acciaio di [Specifica del file JSON del modello](general_Model_JSON_specification.md) come file `.ram`. I valori sono disposti in righe secondo il loro significato:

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

Un collegamento al file `model-00000012.ram` memorizzato nella stessa cartella:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Note di implementazione

**Coerenza:** Il file non contiene né i nomi dei valori né le loro posizioni. Un valore mancante o in eccesso rende quindi illeggibile il resto del file. Gli indici di nodi, elementi ed entità non vengono controllati all'apertura del file.

**Precisione:** Il file `.rbm` memorizza i numeri in modo esatto. Nel file `.ram` l'applicazione scrive i numeri con tutte le cifre necessarie per rileggere lo stesso numero. Le versioni precedenti scrivevano solo 6 cifre significative.

**Record:** Il file del modello `model.rbm` è un modello completo con gli ultimi risultati salvati. Ogni passo temporale, modo o frequenza di una soluzione dipendente dal tempo, modale o armonica viene salvato in un proprio file, ad es. `model-00000012.rbm`. Un modello senza una soluzione di questo tipo è un unico file. Lo stesso vale per i file `.ram`.

**Tipi sconosciuti:** Un identificatore di tipo sconosciuto non viene segnalato come errore. Viene sostituito dal tipo "none", ad es. `var-none`.

**File di testo meno recenti:** Le versioni precedenti dell'applicazione scrivevano i valori `Bool` nei file `.ram` come caratteri con codici 0 e 1. Questi file possono ancora essere aperti.
