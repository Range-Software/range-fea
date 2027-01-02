# Spécification des fichiers RBM et RAM de modèle

## 1. Présentation

Ce document décrit les deux formats Range utilisés pour enregistrer les modèles d'éléments finis. Tous deux contiennent les mêmes valeurs dans le même ordre : le fichier `.rbm` est binaire, le fichier `.ram` est un fichier texte.

Le contenu est le même que dans le format JSON et la signification de chaque champ est décrite dans [Spécification du fichier JSON de modèle](general_Model_JSON_specification.md). Ce document décrit la façon dont les valeurs sont enregistrées.

_Remarque : Pour échanger des modèles avec d'autres logiciels, utilisez le format JSON. Il est plus facile à écrire et son contenu est vérifié à l'ouverture du fichier._

## 2. Structure

### 2.1 Types de base

| Type | `.rbm` | `.ram` |
|------|------|------|
| `Bool` | 1 octet, 0 ou 1 | `0` ou `1` |
| `Int32` | 4 octets, entier signé | Nombre décimal sans zéros initiaux |
| `UInt32` | 4 octets, entier non signé | Nombre décimal sans zéros initiaux |
| `Float64` | 8 octets, nombre à virgule flottante IEEE 754 | Nombre décimal, p. ex. `0.001` ou `1e-10` |
| `String` | Nombre d'octets de type `UInt32` suivi du texte en UTF-8, sans zéro final | Texte en UTF-8 entre guillemets doubles |
| `Vector` | 3 valeurs `Float64` : x, y, z | 3 nombres : x, y, z |
| `Version` | 4 valeurs `UInt32` : version majeure, version mineure, révision et 0 | `major.minor.release` |

**Fichiers binaires :** Les nombres sont enregistrés dans l'ordre des octets little-endian. Les valeurs se suivent sans remplissage ni séparateurs.

**Fichiers texte :** Les valeurs sont séparées par des espaces blancs. Peu importe qu'elles soient sur une seule ligne ou sur des lignes distinctes. Les guillemets peuvent être omis si le texte n'est pas vide et ne contient pas d'espace blanc. Le texte ne peut pas contenir de guillemet double, l'application le remplace par deux apostrophes. Les commentaires ne sont pas pris en charge.

### 2.2 Dispositions

Les chapitres suivants énumèrent les valeurs de chaque objet dans l'ordre où elles sont enregistrées. Chaque ligne contient le nom de la valeur, son type et éventuellement la condition sous laquelle la valeur est présente :

- `Type[]` est une liste : le nombre d'éléments de type `UInt32` suivi des éléments.
- `Type[4]` est un nombre fixe d'éléments, leur nombre n'est pas enregistré.
- `> 1.4.0` signale une valeur présente uniquement dans les fichiers dont la version est supérieure à 1.4.0.

Toutes les autres valeurs sont toujours présentes. Les noms des valeurs ne sont pas enregistrés dans le fichier.

## 3. En-tête du fichier

Chaque fichier commence par un en-tête :

```
FileHeader
    version                 Version
    type                    Int32
    information             String
```

| Champ | Description |
|-------|-------------|
| version | Version du format de fichier, actuellement `1.5.3` |
| type | 1 - modèle, 5 - lien. Les fichiers d'autres types ne sont pas des modèles |
| information | Chemin du fichier cible dans un lien, vide dans un modèle |

**Fichiers de lien :** Un lien se compose uniquement de l'en-tête. Le chemin dans `information` est relatif au dossier du lien et le fichier cible est ouvert à la place du lien. Un lien peut pointer vers un autre lien, 32 au plus sont suivis. Les liens ne sont plus écrits. Dans les versions antérieures, le fichier de modèle était un lien vers le fichier contenant les derniers résultats enregistrés, ou vers `model-00000.rbm` si le modèle n'avait pas d'enregistrements.

## 4. Modèle

Le fichier d'un modèle contient un seul objet Model :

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

Un champ scalaire a la même disposition qu'un champ vectoriel. Ses tailles de points ne sont enregistrées que dans le format JSON. La valeur `selected` indique si le modèle est sélectionné dans l'application.

## 5. Maillage

```
Node
    x                       Float64
    y                       Float64
    z                       Float64

Element
    type                    String
    nodeIDs                 UInt32[]
```

Les coordonnées sont en `m`. Les nœuds et les éléments sont référencés par leur position dans la liste, à partir de 0. Les types d'éléments et l'ordre de leurs nœuds sont énumérés dans [Spécification du fichier JSON de modèle](general_Model_JSON_specification.md).

## 6. Entités

### 6.1 Propriétés d'affichage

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

### 6.2 Point, ligne, surface et volume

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

### 6.3 Matériau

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

Un matériau est toujours présent. Une entité sans matériau en a un dont le nom est vide et qui n'a pas de propriétés. Dans les fichiers binaires jusqu'à la version 1.1.0, `id` est un nombre `Int32`.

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

Une entité reçoit l'accélération gravitationnelle et la température par défaut à l'ouverture du fichier, sauf si `environmentConditions` contient des conditions de ces types.

## 7. Entités de visualisation des résultats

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

## 8. Problème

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

## 9. Résultats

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

Un modèle qui n'a pas été résolu n'a ni variables ni réactions d'appui. Les listes de voisins peuvent être vides, les voisins sont alors calculés à l'ouverture du fichier.

Les deux dernières valeurs ont été ajoutées à la fin du fichier sans changement de version. Les fichiers plus anciens se terminent par `volumeNeighbors`.

## 10. Versions

| Version | Valeurs ajoutées |
|---------|--------------|
| > 0.3.2 | `matrixSolverGMRES` |
| > 0.3.3 | `type3d` des champs vectoriels et scalaires |
| > 0.3.4 | `meshSetup` |
| > 1.1.0 | `id` d'un matériau est un `String` |
| > 1.2.0 | `explicitLocalDirection`, `acousticSetup` |
| > 1.3.0 | `cvgValue` d'une tâche |
| > 1.3.1 | `particleSetup` |
| > 1.3.2 | `stressSetup` |
| > 1.4.0 | `drawBoundaryConditions` |
| > 1.5.0 | `lineWidth` d'une ligne de courant |
| > 1.5.1 | `fluidSetup` |
| > 1.5.2 | `interfaceTracking` |

Les fichiers sont toujours écrits dans la version actuelle. Un fichier d'une version plus récente que celle prise en charge par l'application est ouvert avec un avertissement et peut ne pas être lu correctement.

## 11. Exemple

Voici le tétraèdre en acier de [Spécification du fichier JSON de modèle](general_Model_JSON_specification.md) sous forme de fichier `.ram`. Les valeurs sont réparties en lignes selon leur signification :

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

Un lien vers le fichier `model-00000012.ram` enregistré dans le même dossier :

```
1.5.3
5
"model-00000012.ram"
```

## 12. Notes d'implémentation

**Cohérence :** Le fichier ne contient ni les noms des valeurs ni leurs positions. Une valeur manquante ou en trop rend donc illisible le reste du fichier. Les indices des nœuds, des éléments et des entités ne sont pas vérifiés à l'ouverture du fichier.

**Précision :** Le fichier `.rbm` enregistre les nombres exactement. Dans le fichier `.ram`, l'application écrit les nombres avec autant de chiffres qu'il en faut pour relire le même nombre. Les anciennes versions n'écrivaient que 6 chiffres significatifs.

**Enregistrements :** Le fichier de modèle `model.rbm` est un modèle complet avec les derniers résultats enregistrés. Chaque pas de temps, mode ou fréquence d'une solution dépendant du temps, modale ou harmonique est enregistré dans son propre fichier, p. ex. `model-00000012.rbm`. Un modèle sans solution de ce type est un seul fichier. Il en va de même pour les fichiers `.ram`.

**Types inconnus :** Un identifiant de type inconnu n'est pas signalé comme une erreur. Il est remplacé par le type "none", p. ex. `var-none`.

**Anciens fichiers texte :** Les anciennes versions de l'application écrivaient les valeurs `Bool` dans les fichiers `.ram` sous forme de caractères de codes 0 et 1. Ces fichiers peuvent toujours être ouverts.
