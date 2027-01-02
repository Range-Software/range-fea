# Специфікація RBM- і RAM-файлів моделі

## 1. Огляд

Цей документ описує два формати Range для збереження скінченно-елементних моделей. Обидва містять однакові значення в однаковому порядку: файл `.rbm` двійковий, файл `.ram` текстовий.

Вміст такий самий, як у форматі JSON, а значення окремих полів описано на сторінці [Специфікація JSON-файлу моделі](general_Model_JSON_specification.md). Цей документ описує, як зберігаються значення.

_Примітка: Для обміну моделями з іншим програмним забезпеченням використовуйте формат JSON. Його легше записувати, а його вміст перевіряється під час відкриття файлу._

## 2. Структура

### 2.1 Базові типи

| Тип | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 байт, 0 або 1 | `0` або `1` |
| `Int32` | 4 байти, ціле число зі знаком | Десяткове число без початкових нулів |
| `UInt32` | 4 байти, ціле число без знака | Десяткове число без початкових нулів |
| `Float64` | 8 байтів, число з рухомою комою IEEE 754 | Десяткове число, напр. `0.001` або `1e-10` |
| `String` | Кількість байтів типу `UInt32`, за якою йде текст у UTF-8 без кінцевого нуля | Текст у UTF-8 у подвійних лапках |
| `Vector` | 3 значення `Float64`: x, y, z | 3 числа: x, y, z |
| `Version` | 4 значення `UInt32`: основний номер, додатковий номер, номер випуску та 0 | `major.minor.release` |

**Двійкові файли:** Числа зберігаються в порядку байтів little-endian. Значення йдуть одне за одним без заповнення та без роздільників.

**Текстові файли:** Значення розділені пробільними символами. Неважливо, чи вони в одному рядку, чи в окремих рядках. Лапки можна пропустити, якщо текст не порожній і не містить пробільних символів. Текст не може містити подвійних лапок, програма замінює їх двома апострофами. Коментарі не підтримуються.

### 2.2 Розташування значень

У наступних розділах наведено значення кожного об’єкта в тому порядку, у якому вони зберігаються. Кожен рядок містить назву значення, його тип і, за потреби, умову, за якої значення присутнє:

- `Type[]` — це список: кількість елементів списку типу `UInt32`, за якою йдуть самі елементи.
- `Type[4]` — це фіксована кількість елементів, вона не зберігається.
- `> 1.4.0` позначає значення, яке є лише у файлах з версією, вищою за 1.4.0.

Усі інші значення присутні завжди. Назви значень у файлі не зберігаються.

## 3. Заголовок файлу

Кожен файл починається із заголовка:

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Поле | Опис |
|-------|-------------|
| version | Версія формату файлу, наразі `1.5.3` |
| type | 1 - модель, 5 - посилання. Файли інших типів не є моделями |
| information | Шлях до цільового файлу в посиланні, порожній у моделі |

**Файли посилань:** Посилання складається лише із заголовка. Шлях в `information` задано відносно папки посилання, і замість посилання відкривається цільовий файл. Посилання може вказувати на інше посилання, програма переходить щонайбільше за 32 посиланнями. Посилання більше не записуються. У старіших версіях файл моделі був посиланням на файл з останніми збереженими результатами або на `model-00000.rbm`, якщо модель не мала записів.

## 4. Модель

Файл моделі містить один об’єкт Model:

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

Скалярне поле має таке саме розташування значень, як і векторне. Розміри його точок зберігаються лише у форматі JSON. Значення `selected` вказує, чи вибрано модель у програмі.

## 5. Сітка

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Координати задано в `m`. На вузли та елементи посилаються за їхньою позицією у списку, починаючи з 0. Типи елементів і порядок їхніх вузлів наведено на сторінці [Специфікація JSON-файлу моделі](general_Model_JSON_specification.md).

## 6. Сутності

### 6.1 Властивості відображення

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

### 6.2 Точка, лінія, поверхня та об’єм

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

### 6.3 Матеріал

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

Матеріал присутній завжди. Сутність без матеріалу має матеріал із порожньою назвою та без властивостей. У двійкових файлах до версії 1.1.0 включно `id` є числом `Int32`.

### 6.4 Умови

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

Під час відкриття файлу сутність отримує типові гравітаційне прискорення та температуру, якщо `environmentConditions` не містить умов цих типів.

## 7. Сутності для показу результатів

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

## 8. Задача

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

## 9. Результати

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

Модель, яку не було розв’язано, не має змінних і реакцій опор. Списки сусідів можуть бути порожніми, тоді сусіди обчислюються під час відкриття файлу.

Останні два значення додано в кінець файлу без зміни версії. Старіші файли закінчуються на `volumeNeighbors`.

## 10. Версії

| Версія | Додані значення |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` векторних і скалярних полів |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` матеріалу має тип `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` завдання |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` лінії течії |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Файли завжди записуються в поточній версії. Файл із новішою версією, ніж підтримує програма, відкривається з попередженням і може бути прочитаний неправильно.

## 11. Приклад

Нижче наведено сталевий тетраедр зі сторінки [Специфікація JSON-файлу моделі](general_Model_JSON_specification.md) як файл `.ram`. Значення розташовано в рядках за їхнім змістом:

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

Посилання на файл `model-00000012.ram`, збережений у тій самій папці:

```
1.5.3
5
"model-00000012.ram"
```

## 12. Примітки щодо реалізації

**Узгодженість:** Файл не містить ні назв значень, ні їхніх позицій. Тому через пропущене або зайве значення решту файлу неможливо прочитати. Індекси вузлів, елементів і сутностей під час відкриття файлу не перевіряються.

**Точність:** Файл `.rbm` зберігає числа точно. У файл `.ram` програма записує числа з такою кількістю цифр, яка потрібна, щоб прочитати те саме число. Старіші версії записували лише 6 значущих цифр.

**Записи:** Файл моделі `model.rbm` — це вся модель з останніми збереженими результатами. Кожен часовий крок, мода або частота нестаціонарного, модального чи гармонічного розв’язку зберігається у власному файлі, напр. `model-00000012.rbm`. Модель без такого розв’язку — це один файл. Те саме стосується файлів `.ram`.

**Невідомі типи:** Про невідомий ідентифікатор типу не повідомляється як про помилку. Його замінює тип "none", напр. `var-none`.

**Старіші текстові файли:** Старіші версії програми записували у файли `.ram` значення `Bool` як символи з кодами 0 і 1. Такі файли все ще можна відкрити.
