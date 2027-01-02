# Spécification du fichier JSON de modèle

## 1. Présentation

Ce document décrit le format JSON d'un modèle. Un objet JSON contient un modèle : son maillage, ses entités avec leurs matériaux et conditions, la configuration du problème à résoudre et les résultats calculés.

Les fichiers portent l'extension `.json` et sont encodés en UTF-8.

_Remarque : L'application enregistre les nouveaux modèles dans ce format. Les modèles peuvent aussi être enregistrés dans les fichiers `.rbm` (binaire) et `.ram` (texte), plus petits et plus rapides à lire : sélectionnez "Fichiers de modèle Range" dans la boîte de dialogue d'enregistrement et donnez au nom du fichier l'extension `.rbm` ou `.ram`. Un modèle ouvert depuis un tel fichier est enregistré dans son format d'origine._

## 2. Structure de premier niveau

Le fichier JSON contient un seul objet Model avec les clés suivantes :

| Clé | Type | Description |
|-----|------|-------------|
| name | Chaîne | Nom du modèle |
| description | Chaîne | Description du modèle |
| nodes | Tableau | Tableau d'objets Node, voir [Maillage](#4-maillage) |
| elements | Tableau | Tableau d'objets Element |
| points | Tableau | Tableau d'objets Point, voir [Entités](#5-entités) |
| lines | Tableau | Tableau d'objets Line |
| surfaces | Tableau | Tableau d'objets Surface |
| volumes | Tableau | Tableau d'objets Volume |
| vectorFields | Tableau | Tableau d'objets Vector Field, voir [Entités de visualisation des résultats](#7-entités-de-visualisation-des-résultats) |
| scalarFields | Tableau | Tableau d'objets Scalar Field |
| streamLines | Tableau | Tableau d'objets Stream Line |
| cuts | Tableau | Tableau d'objets Cut |
| isos | Tableau | Tableau d'objets Iso |
| data | Objet | Données d'affichage du modèle avec un seul champ booléen `selected` |
| problem | Objet Problem | Configuration du problème, voir [Problème](#8-problème) |
| results | Objet Results | Résultats calculés, voir [Résultats](#9-résultats) |
| surfaceNeighbors | Tableau | Voisins des éléments de surface, voir [Voisins des éléments](#43-voisins-des-éléments) |
| volumeNeighbors | Tableau | Voisins des éléments de volume |

Le fichier ne contient pas de version de format.

## 3. Conventions

**Clés facultatives :** Une clé omise, ou dont la valeur est d'un autre type, conserve sa valeur par défaut. Seules `nodes` et `elements` doivent toujours être présentes. Les champs marqués comme obligatoires dans les tableaux ci-dessous sont ceux sans lesquels l'objet n'est pas utilisable.

**Indices :** Les nœuds, les éléments et les entités n'ont pas d'identifiant propre. On y fait référence par leur position dans le tableau, à partir de 0.

**Vecteur :** Un tableau d'exactement 3 nombres `[x, y, z]`.

**Nombres non finis :** JSON ne peut pas les représenter, ils sont enregistrés sous forme de chaînes "nan", "inf" et "-inf".

**Entiers :** Les quantités et les indices doivent être des nombres entiers non négatifs. Si un seul élément d'un tableau d'indices n'est pas valide, tout le tableau est ignoré.

**Unités :** Toutes les valeurs sont en unités SI, les coordonnées sont en `m`.

**Codes numériques :** Certaines options sont enregistrées sous forme de nombres et non de noms. Un code inconnu est ignoré et la valeur par défaut est utilisée.

## 4. Maillage

### 4.1 Objet Node

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| x | Nombre | Oui | Coordonnée X en `m` |
| y | Nombre | Oui | Coordonnée Y en `m` |
| z | Nombre | Oui | Coordonnée Z en `m` |

### 4.2 Objet Element

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| type | Chaîne | Oui | Type d'élément, voir le tableau ci-dessous |
| nodeIDs | Tableau\<Entier\> | Oui | Indices des nœuds de l'élément, leur nombre doit correspondre au type d'élément |

| Type | Entité | Nœuds | Description |
|------|--------|-------|-------------|
| `elem-point` | Point | 1 | Point |
| `elem-truss1` | Ligne | 2 | Ligne linéaire |
| `elem-truss2` | Ligne | 3 | Ligne quadratique : deux extrémités et le milieu |
| `elem-triangle1` | Surface | 3 | Triangle linéaire |
| `elem-triangle2` | Surface | 6 | Triangle quadratique : trois sommets et milieux des arêtes 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Surface | 4 | Quadrilatère linéaire |
| `elem-tetrahedron1` | Volume | 4 | Tétraèdre linéaire |
| `elem-tetrahedron2` | Volume | 10 | Tétraèdre quadratique : quatre sommets et milieux des arêtes 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Les identifiants `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` et `elem-hexahedron1` sont réservés à des éléments qui ne sont pas implémentés.

_Remarque : L'identifiant du quadrilatère linéaire s'écrit `elem-1uadrilateral1`. Cette graphie fait partie du format de fichier, `elem-quadrilateral1` n'est pas reconnu._

### 4.3 Voisins des éléments

`surfaceNeighbors` et `volumeNeighbors` contiennent un tableau d'indices d'éléments pour chaque élément du modèle, dans l'ordre de `elements`. Les éléments d'une autre nature ont un tableau vide. Deux éléments sont voisins s'ils partagent une arête (éléments de surface) ou une face (éléments de volume).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Les deux clés peuvent être omises, les voisins sont alors calculés à l'ouverture du fichier. Il en va de même si les listes ne correspondent pas aux éléments.

## 5. Entités

### 5.1 Champs communs

Toutes les entités, y compris celles de visualisation des résultats, ont ces champs :

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| name | Chaîne | Non | Nom de l'entité |
| data | Objet Display Data | Non | Propriétés d'affichage |

### 5.2 Objets Point, Line, Surface et Volume

Ces entités sont composées d'éléments. Outre les champs communs, elles ont :

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| elementIDs | Tableau\<Entier\> | Oui | Indices des éléments qui forment l'entité |
| material | Objet Material | Non | Matériau, voir [Spécification du fichier JSON de matériau](general_Material_JSON_specification.md) |
| boundaryConditions | Tableau | Non | Tableau d'objets Boundary Condition |
| initialConditions | Tableau | Non | Tableau d'objets Initial Condition |
| environmentConditions | Tableau | Non | Tableau d'objets Environment Condition |

Une entité a au plus une condition de chaque type. Si un type est répété, la dernière est utilisée.

Si `environmentConditions` est omis, l'entité reçoit l'accélération de la pesanteur et la température par défaut. Un tableau vide signifie qu'il n'y a aucune condition d'environnement.

Chaque sorte d'entité, sauf le volume, a une propriété géométrique :

| Entité | Champ | Type | Description |
|--------|-------|------|-------------|
| Point | volume | Nombre | Volume du point en `m^3` |
| Ligne | crossArea | Nombre | Aire de la section de la ligne en `m^2` |
| Surface | thickness | Nombre | Épaisseur de la surface en `m` |

### 5.3 Indice de groupe d'entités

Les champs nommés `elementGroupIDs` font référence aux entités par un indice commun. Il compte d'abord tous les points, puis les lignes, les surfaces et les volumes. Dans un modèle avec 1 point, 0 ligne et 3 surfaces, la première surface a l'indice 1 et le premier volume l'indice 4.

### 5.4 Objet Display Data

| Champ | Type | Par défaut | Description |
|-------|------|---------|-------------|
| visible | Booléen | false | L'entité est affichée |
| selected | Booléen | false | L'entité est sélectionnée |
| color | Tableau\<Entier\> | aléatoire | Rouge, vert, bleu et alpha (0-255), exactement 4 nombres |
| drawWire | Booléen | false | Dessiner en fil de fer |
| drawEdges | Booléen | false | Dessiner les arêtes des éléments |
| drawNodes | Booléen | false | Dessiner les nœuds des éléments |
| drawElementNumbers | Booléen | false | Dessiner les numéros des éléments |
| drawNodeNumbers | Booléen | false | Dessiner les numéros des nœuds |
| drawArrowHeads | Booléen | false | Dessiner les pointes des flèches |
| drawEqualArrowLength | Booléen | false | Dessiner des flèches de même longueur |
| drawArrowFrom | Booléen | true | Les flèches partent du nœud, sinon elles pointent vers lui |
| drawBoundaryConditions | Booléen | false | Dessiner les symboles des conditions aux limites |
| colorByPatch | Booléen | false | Couleur selon la facette d'éléments |
| colorByViewFactor | Booléen | false | Couleur selon le facteur de forme |
| variables | Tableau | vide | Résultats affichés sur l'entité, objets avec les champs `type` (Chaîne, voir [Variables](#11-variables)) et `displayType` (Entier) |

La valeur `displayType` est la somme de 1 (couleur selon la valeur) et de 2 (déformation selon le déplacement), 0 n'affiche rien.

_Remarque : Les entités ne sont visibles que si `visible` vaut true._

## 6. Conditions

### 6.1 Champs communs

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| type | Chaîne | Oui | Type de condition, voir les tableaux ci-dessous |
| name | Chaîne | Oui | Nom de la condition |
| components | Tableau | Oui | Tableau d'objets Component, dans l'ordre donné par les tableaux ci-dessous |
| problemTypeMask | Entier | Oui | Somme des codes des types de problèmes auxquels la condition s'applique, voir [Types de problèmes](#10-types-de-problèmes) |
| applyOnPoint | Booléen | Limites uniquement | La condition peut être appliquée aux points |
| applyOnLine | Booléen | Limites uniquement | La condition peut être appliquée aux lignes |
| applyOnSurface | Booléen | Limites uniquement | La condition peut être appliquée aux surfaces |
| applyOnVolume | Booléen | Limites uniquement | La condition peut être appliquée aux volumes |

_Remarque : Ces champs ne sont pas complétés à partir du type de condition. Ils doivent tous être écrits avec les valeurs données dans les tableaux ci-dessous._

### 6.2 Objet Component

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| type | Chaîne | Oui | Variable imposée, voir [Variables](#11-variables) |
| keyType | Chaîne | Non | Grandeur dont dépendent les valeurs, `var-time` |
| table | Tableau | Oui | Tableau d'objets avec les champs `key` (temps en `s`) et `value` (dans les unités de la variable), au moins un |
| enabled | Booléen | Non | La composante est utilisée, true si omis. S'applique aux conditions avec des composantes facultatives |
| name | Chaîne | Non | Nom de la composante, repris de la variable s'il est omis |
| units | Chaîne | Non | Unités de la composante, reprises de la variable si elles sont omises. Les valeurs ne sont pas converties |

Le tableau est évalué comme dans le fichier de matériau : une seule entrée est une valeur constante, les valeurs entre deux instants sont interpolées linéairement et, en dehors du tableau, la valeur de l'entrée la plus proche est utilisée.

### 6.3 Objet Boundary Condition

Outre les champs communs, une condition aux limites a :

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| explicit | Booléen | Oui | La condition impose la valeur de la variable résolue |
| optional | Booléen | Oui | Les composantes peuvent être désactivées une à une. True uniquement pour `bc-displacement` |
| hasLocalDirection | Booléen | Oui | La condition agit dans une direction locale. True uniquement pour `bc-normal_displacement` et `bc-roller_displacement` |
| explicitLocalDirection | Booléen | Non | Utiliser `direction` au lieu de la direction donnée par la géométrie, false si omis. Les points utilisent toujours `direction` |
| direction | Vecteur | Non | Direction locale, `[0, 0, 1]` si omise |

La colonne **Sur** indique les entités auxquelles la condition peut être appliquée : point (P), ligne (L), surface (S) et volume (V).

| Type | Nom | Sur | explicit | problemTypeMask | Composantes |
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

### 6.4 Objet Initial Condition

Une condition initiale n'a que les champs communs.

| Type | Nom | problemTypeMask | Composantes |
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

### 6.5 Objet Environment Condition

Une condition d'environnement n'a que les champs communs.

| Type | Nom | problemTypeMask | Composantes |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entités de visualisation des résultats

Elles ont toutes les [champs communs](#51-champs-communs) d'une entité. Le champ `variableType` est un identifiant de la liste [Variables](#11-variables), le champ `elementGroupIDs` indique les entités sur lesquelles le résultat est dessiné, voir [Indice de groupe d'entités](#53-indice-de-groupe-dentités).

| Objet | Champ | Type | Obligatoire | Description |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Chaîne | Oui | Variable affichée |
| Vector Field | elementGroupIDs | Tableau\<Entier\> | Oui | Entités sur lesquelles le champ est dessiné |
| Vector Field | type3d | Booléen | Non | Dessiner des flèches tridimensionnelles, true si omis |
| Scalar Field | variableType | Chaîne | Oui | Variable affichée |
| Scalar Field | elementGroupIDs | Tableau\<Entier\> | Oui | Entités sur lesquelles le champ est dessiné |
| Scalar Field | type3d | Booléen | Non | Dessiner des symboles tridimensionnels, true si omis |
| Scalar Field | minPointSize | Nombre | Non | Plus petite taille de point, 0 si omise |
| Scalar Field | maxPointSize | Nombre | Non | Plus grande taille de point, 10 si omise |
| Stream Line | variableType | Chaîne | Oui | Variable vectorielle suivie par la ligne |
| Stream Line | position | Vecteur | Oui | Position de départ en `m` |
| Stream Line | lineWidth | Entier | Non | Épaisseur de la ligne en pixels (1-16), 1 si omise |
| Cut | plane | Objet | Oui | Plan de coupe avec les champs `position` (Vecteur) et `normal` (Vecteur) |
| Cut | elementGroupIDs | Tableau\<Entier\> | Oui | Entités coupées |
| Iso | variableType | Chaîne | Oui | Variable à partir de laquelle la surface est construite |
| Iso | variableValue | Nombre | Oui | Valeur de la variable sur la surface |
| Iso | elementGroupIDs | Tableau\<Entier\> | Oui | Entités dans lesquelles la surface est construite |

## 8. Problème

### 8.1 Objet Problem

| Champ | Type | Description |
|-------|------|-------------|
| taskTree | Objet Task | Types de problèmes à résoudre et leur ordre |
| timeSolver | Objet Time Solver | Solution dépendante du temps |
| matrixSolvers | Tableau | Tableau d'objets Matrix Solver |
| monitoringPoints | Objet | Objet avec un seul champ `points`, un tableau d'objets Monitoring Point |
| setup | Objet Setup | Réglages des différents types de problèmes |

### 8.2 Objet Task

| Champ | Type | Par défaut | Description |
|-------|------|---------|-------------|
| problemType | Chaîne | "" | Type de problème, voir [Types de problèmes](#10-types-de-problèmes). Une chaîne vide est un groupe de tâches |
| children | Tableau | vide | Tableau d'objets Task résolus l'un après l'autre, utilisé uniquement par un groupe |
| nIterations | Entier | 1 | Nombre de répétitions du groupe |
| cvgValue | Nombre | 1e-5 | Valeur de convergence qui met fin plus tôt aux répétitions, avec 0 elles sont toutes exécutées |

La tâche supérieure est un groupe, les types de problèmes sont ses enfants :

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

### 8.3 Objet Time Solver

| Champ | Type | Par défaut | Description |
|-------|------|---------|-------------|
| enabled | Booléen | false | Résoudre un problème dépendant du temps |
| timeMarchApproximation | Entier | 0 | 0 - différence centrée, 1 - différence arrière, 2 - différence avant |
| inputStartTime | Nombre | 0 | Temps initial en `s` |
| inputTimeStepSize | Nombre | 0.001 | Taille du pas de temps en `s` |
| inputNTimeSteps | Entier | 1 | Nombre de pas de temps |
| outputFrequency | Entier | 1 | Les résultats sont enregistrés tous les n pas de temps |
| times | Tableau\<Nombre\> | un pas | Temps de tous les pas de temps en `s` |
| currentTimeStep | Entier | 0 | Indice du pas de temps actuel dans `times` |
| computedTime | Nombre | 0 | Dernier temps calculé en `s` |

### 8.4 Objet Matrix Solver

| Champ | Type | Par défaut | Description |
|-------|------|---------|-------------|
| type | Entier |  | 1 - gradient conjugué (CG), 2 - résidu minimal généralisé (GMRES) |
| nInnerIterations | Entier | 10 (CG), 200 (GMRES) | Nombre d'itérations internes |
| nOuterIterations | Entier | 1000 (CG), 10 (GMRES) | Nombre d'itérations externes |
| solverCvgValue | Nombre | 1e-10 | Valeur de convergence |
| outputFrequency | Entier | 100 | La convergence est écrite toutes les n itérations |

Un objet sans `type` valide est ignoré. Un solveur non mentionné conserve sa configuration par défaut.

### 8.5 Objet Monitoring Point

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| variableType | Chaîne | Oui | Variable surveillée, voir [Variables](#11-variables) |
| position | Vecteur | Oui | Position en `m` |

### 8.6 Objet Setup

| Objet | Champ | Type | Par défaut | Description |
|--------|-------|------|---------|-------------|
|  | restart | Booléen | false | Continuer à partir des résultats enregistrés |
| radiationSetup | resolution | Entier | 200 | Résolution des facteurs de forme : 100 - faible, 200 - moyenne, 300 - élevée |
| radiationSetup | viewFactorMatrixFile | Chaîne | "" | Fichier de la matrice des facteurs de forme |
| modalSetup | method | Entier | 1 | 0 - mode dominant, 1 - plusieurs modes |
| modalSetup | nIterations | Entier | 100 | Nombre d'itérations |
| modalSetup | nModesToExtract | Entier | 10 | Nombre de modes à extraire |
| modalSetup | convergenceValue | Nombre | 1e-9 | Valeur de convergence |
| modalSetup | mode | Entier | 0 | Indice du mode actuel |
| modalSetup | frequency | Nombre | 0 | Fréquence du mode actuel en `Hz` |
| meshSetup | variables | Tableau\<Chaîne\> | vide | Variables selon lesquelles le maillage est raffiné |
| meshSetup | minEdgeLength | Nombre | 0 | Longueur minimale d'arête en `m` |
| meshSetup | maxEdgeLength | Nombre | 0 | Longueur maximale d'arête en `m` |
| acousticSetup | analysisType | Entier | 0 | 0 - transitoire, 1 - harmonique |
| acousticSetup | frequencyStart | Nombre | 20 | Première fréquence en `Hz` |
| acousticSetup | frequencyStep | Nombre | 20 | Incrément de fréquence en `Hz` |
| acousticSetup | nFrequencies | Entier | 1 | Nombre de fréquences |
| acousticSetup | referencePressure | Nombre | 2e-5 | Pression de référence du niveau de pression acoustique en `Pa` |
| acousticSetup | frequencyIndex | Entier | 0 | Indice de la fréquence actuelle |
| particleSetup | maximumSaturation | Nombre | 0 | Concentration maximale possible en `kg/m^3`, 0 signifie illimitée |
| particleSetup | diffusionCoefficient | Nombre | 0 | Coefficient de diffusion en `m^2/s` |
| stressSetup | transientType | Entier | 0 | 0 - dynamique, 1 - quasi statique |
| stressSetup | hhtAlpha | Nombre | 0 | Coefficient de Hilber-Hughes-Taylor de -1/3 à 0 |
| stressSetup | lumpedMass | Booléen | false | Utiliser la matrice de masse concentrée |
| fluidSetup | turbulenceModel | Entier | 0 | 0 - aucun (laminaire), 1 - zéro équation, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Nombre | 0.05 | Intensité de turbulence à l'entrée de 0 à 1, utilisée par k-epsilon |
| fluidSetup | interfaceTracking | Booléen | false | Suivre l'interface de deux fluides |

## 9. Résultats

Un modèle qui n'a pas été résolu n'a pas besoin de cet objet.

### 9.1 Objet Results

| Champ | Type | Description |
|-------|------|-------------|
| nNodes | Entier | Nombre de nœuds auxquels appartiennent les résultats |
| nElements | Entier | Nombre d'éléments auxquels appartiennent les résultats |
| variables | Tableau | Tableau d'objets Variable |
| supportReactions | Tableau | Tableau d'objets Support Reaction |
| appliedLoad | Vecteur | Charge totale appliquée en `N` |

Les tailles `nNodes` et `nElements` sont reprises du maillage à l'ouverture du fichier. Une variable dont le nombre de valeurs ne correspond pas au maillage est supprimée.

### 9.2 Objet Variable

| Champ | Type | Obligatoire | Description |
|-------|------|----------|-------------|
| type | Chaîne | Oui | Type de variable, voir [Variables](#11-variables) |
| applyType | Entier | Oui | À quoi appartiennent les valeurs : 1 - nœuds, 2 - éléments |
| name | Chaîne | Oui | Nom de la variable |
| units | Chaîne | Oui | Unités de la variable |
| vectors | Tableau | Oui | Un objet pour un scalaire, trois (x, y, z) pour un vecteur |
| data | Objet | Non | Réglages d'affichage de la variable |

Chaque objet de `vectors` a les champs `name` (Chaîne), `units` (Chaîne) et `values` (Tableau\<Nombre\>) avec une valeur pour chaque nœud ou élément.

L'objet `data` a les champs :

| Champ | Type | Description |
|-------|------|-------------|
| minDisplayValue | Nombre | Plus petite valeur affichée |
| maxDisplayValue | Nombre | Plus grande valeur affichée |
| displayValueRange | Booléen | Afficher la plage de valeurs |
| valueRangeName | Chaîne | Nom de la plage de valeurs |
| scale | Nombre | Échelle des vecteurs ou de la déformation |

### 9.3 Objet Support Reaction

| Champ | Type | Description |
|-------|------|-------------|
| entityType | Entier | Sorte de l'entité d'appui : 1 - point, 2 - ligne, 4 - surface, 8 - volume |
| name | Chaîne | Nom de l'entité d'appui |
| force | Vecteur | Force de réaction en `N` |

## 10. Types de problèmes

| Type | Nom | Code |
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

_Remarque : Le problème d'onde général (`prb-wave`) est réservé et n'est pas proposé par l'application._

Le code est utilisé dans `problemTypeMask`. Par exemple, 96 (32 + 64) désigne à la fois le transfert de chaleur dans les fluides et le transfert de chaleur.

## 11. Variables

| Type | Nom | Unités |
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

_Remarque : Les identifiants `var-acoustic_particle_velocitty` et `var-heat_transfer_coefficientt` font partie du format de fichier, y compris leur graphie._

## 12. Exemple

Voici un exemple de tétraèdre en acier avec une température imposée sur l'une de ses faces, préparé pour un calcul de transfert de chaleur :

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

## 13. Notes d'implémentation

**Cohérence :** Un fichier est refusé si un élément a un type inconnu ou un nombre de nœuds incorrect, ou si `nodeIDs` ou `elementIDs` contiennent un indice inexistant. Les indices non valides dans `elementGroupIDs` sont supprimés. Les entités ne peuvent contenir que des éléments de leur propre sorte.

**Compression :** Un fichier avec l'extension `.json.gz` est le même JSON compressé par gzip, en général à environ un quart de la taille. Il peut être décompressé avec les outils courants. L'application l'écrit lorsque *Présentation du fichier JSON* dans les *Paramètres de l'application* est réglée sur *Compressée*, ou lorsque "Fichiers de modèle JSON compressés" est sélectionné dans la boîte de dialogue d'enregistrement.

**Enregistrements :** Chaque pas de temps, mode ou fréquence d'une solution dépendante du temps, modale ou harmonique est enregistré dans son propre fichier, p. ex. `model-00000012.json`. Le fichier du modèle `model.json` est un modèle complet avec les résultats du dernier enregistrement. Un modèle sans une telle solution est un seul fichier.

**Types inconnus :** À l'exception des types d'éléments, un identifiant de type inconnu n'est pas signalé comme une erreur. Il est remplacé par le type "none", par ex. `var-none`.

**Contenu inconnu :** Les clés inconnues sont ignorées et perdues à l'enregistrement du modèle.

**Ordre des clés :** L'ordre des clés n'a pas d'importance. La bibliothèque écrit toutes les clés par ordre alphabétique.
