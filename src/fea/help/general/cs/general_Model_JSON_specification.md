# Specifikace souboru JSON modelu

## 1. Přehled

Tento dokument popisuje formát JSON modelu. Jeden objekt JSON obsahuje jeden model: jeho síť, entity s materiály a podmínkami, nastavení řešené úlohy a vypočtené výsledky.

Soubory mají příponu `.json` a kódování UTF-8.

_Poznámka: Aplikace ukládá nové modely v tomto formátu. Modely lze uložit také do souborů `.rbm` (binární) a `.ram` (textový), které jsou menší a načítají se rychleji: v dialogu pro uložení vyberte "Soubory modelu Range" a zadejte název souboru s příponou `.rbm` nebo `.ram`. Model otevřený z takového souboru se ukládá v původním formátu._

## 2. Struktura nejvyšší úrovně

Soubor JSON obsahuje jediný objekt Model s následujícími klíči:

| Klíč | Typ | Popis |
|-----|------|-------------|
| name | Řetězec | Název modelu |
| description | Řetězec | Popis modelu |
| nodes | Pole | Pole objektů Node, viz [Síť](#4-síť) |
| elements | Pole | Pole objektů Element |
| points | Pole | Pole objektů Point, viz [Entity](#5-entity) |
| lines | Pole | Pole objektů Line |
| surfaces | Pole | Pole objektů Surface |
| volumes | Pole | Pole objektů Volume |
| vectorFields | Pole | Pole objektů Vector Field, viz [Entity pro zobrazení výsledků](#7-entity-pro-zobrazení-výsledků) |
| scalarFields | Pole | Pole objektů Scalar Field |
| streamLines | Pole | Pole objektů Stream Line |
| cuts | Pole | Pole objektů Cut |
| isos | Pole | Pole objektů Iso |
| data | Objekt | Zobrazovací údaje modelu s jediným logickým polem `selected` |
| problem | Objekt Problem | Nastavení úlohy, viz [Úloha](#8-úloha) |
| results | Objekt Results | Vypočtené výsledky, viz [Výsledky](#9-výsledky) |
| surfaceNeighbors | Pole | Sousedé povrchových prvků, viz [Sousedé prvků](#43-sousedé-prvků) |
| volumeNeighbors | Pole | Sousedé objemových prvků |

Soubor neobsahuje verzi formátu.

## 3. Konvence

**Nepovinné klíče:** Klíč, který není uveden nebo má hodnotu jiného typu, si ponechá výchozí hodnotu. Vždy musí být uvedeny pouze `nodes` a `elements`. Pole označená v tabulkách níže jako povinná jsou ta, bez nichž objekt nelze použít.

**Indexy:** Uzly, prvky a entity nemají vlastní identifikátor. Odkazuje se na ně jejich pořadím v poli, počínaje od 0.

**Vektor:** Pole přesně 3 čísel `[x, y, z]`.

**Čísla, která nejsou konečná:** JSON je nedokáže vyjádřit, ukládají se jako řetězce "nan", "inf" a "-inf".

**Celá čísla:** Počty a indexy musí být celá nezáporná čísla. Je-li v poli indexů neplatná byť jen jedna položka, ignoruje se celé pole.

**Jednotky:** Všechny hodnoty jsou v jednotkách SI, souřadnice jsou v `m`.

**Číselné kódy:** Některé volby se ukládají jako čísla, nikoli jako názvy. Neznámý kód se ignoruje a použije se výchozí hodnota.

## 4. Síť

### 4.1 Objekt Node

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| x | Číslo | Ano | Souřadnice X v `m` |
| y | Číslo | Ano | Souřadnice Y v `m` |
| z | Číslo | Ano | Souřadnice Z v `m` |

### 4.2 Objekt Element

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Řetězec | Ano | Typ prvku, viz tabulka níže |
| nodeIDs | Pole\<Celé číslo\> | Ano | Indexy uzlů prvku, jejich počet musí odpovídat typu prvku |

| Typ | Entita | Uzly | Popis |
|------|--------|-------|-------------|
| `elem-point` | Bod | 1 | Bod |
| `elem-truss1` | Čára | 2 | Lineární čára |
| `elem-truss2` | Čára | 3 | Kvadratická čára: dva konce a střed |
| `elem-triangle1` | Povrch | 3 | Lineární trojúhelník |
| `elem-triangle2` | Povrch | 6 | Kvadratický trojúhelník: tři vrcholy a středy hran 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Povrch | 4 | Lineární čtyřúhelník |
| `elem-tetrahedron1` | Objem | 4 | Lineární čtyřstěn |
| `elem-tetrahedron2` | Objem | 10 | Kvadratický čtyřstěn: čtyři vrcholy a středy hran 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Identifikátory `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` a `elem-hexahedron1` jsou vyhrazeny pro prvky, které nejsou implementovány.

_Poznámka: Identifikátor lineárního čtyřúhelníku se píše `elem-1uadrilateral1`. Tento zápis je součástí formátu souboru, `elem-quadrilateral1` není rozpoznán._

### 4.3 Sousedé prvků

`surfaceNeighbors` a `volumeNeighbors` obsahují pro každý prvek modelu jedno pole indexů prvků v pořadí podle `elements`. Prvky jiných druhů mají prázdné pole. Dva prvky jsou sousedé, mají-li společnou hranu (povrchové prvky) nebo stěnu (objemové prvky).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Oba klíče lze vynechat, sousedé se pak vypočtou při otevření souboru. Totéž platí, pokud seznamy neodpovídají prvkům.

## 5. Entity

### 5.1 Společná pole

Všechny entity včetně entit pro zobrazení výsledků mají tato pole:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| name | Řetězec | Ne | Název entity |
| data | Objekt Display Data | Ne | Vlastnosti zobrazení |

### 5.2 Objekty Point, Line, Surface a Volume

Tyto entity se skládají z prvků. Kromě společných polí mají:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| elementIDs | Pole\<Celé číslo\> | Ano | Indexy prvků, které tvoří entitu |
| material | Objekt Material | Ne | Materiál, viz [Specifikace souboru JSON materiálu](general_Material_JSON_specification.md) |
| boundaryConditions | Pole | Ne | Pole objektů Boundary Condition |
| initialConditions | Pole | Ne | Pole objektů Initial Condition |
| environmentConditions | Pole | Ne | Pole objektů Environment Condition |

Entita má nejvýše jednu podmínku každého typu. Pokud se typ opakuje, použije se poslední.

Není-li `environmentConditions` uvedeno, entita dostane výchozí gravitační zrychlení a teplotu. Prázdné pole znamená, že entita nemá žádné podmínky prostředí.

Každý druh entity kromě objemu má jednu geometrickou vlastnost:

| Entita | Pole | Typ | Popis |
|--------|-------|------|-------------|
| Bod | volume | Číslo | Objem bodu v `m^3` |
| Čára | crossArea | Číslo | Plocha průřezu čáry v `m^2` |
| Povrch | thickness | Číslo | Tloušťka povrchu v `m` |

### 5.3 Index skupiny entit

Pole s názvem `elementGroupIDs` odkazují na entity společným indexem. Nejprve se číslují všechny body, poté čáry, povrchy a objemy. V modelu s 1 bodem, 0 čárami a 3 povrchy má první povrch index 1 a první objem index 4.

### 5.4 Objekt Display Data

| Pole | Typ | Výchozí | Popis |
|-------|------|---------|-------------|
| visible | Logická hodnota | false | Entita je zobrazena |
| selected | Logická hodnota | false | Entita je vybrána |
| color | Pole\<Celé číslo\> | náhodná | Červená, zelená, modrá a alfa (0-255), přesně 4 čísla |
| drawWire | Logická hodnota | false | Vykreslit jako drátový model |
| drawEdges | Logická hodnota | false | Vykreslit hrany prvků |
| drawNodes | Logická hodnota | false | Vykreslit uzly prvků |
| drawElementNumbers | Logická hodnota | false | Vykreslit čísla prvků |
| drawNodeNumbers | Logická hodnota | false | Vykreslit čísla uzlů |
| drawArrowHeads | Logická hodnota | false | Vykreslit hroty šipek |
| drawEqualArrowLength | Logická hodnota | false | Vykreslit šipky stejné délky |
| drawArrowFrom | Logická hodnota | true | Šipky směřují od uzlu, jinak směřují k němu |
| drawBoundaryConditions | Logická hodnota | false | Vykreslit symboly okrajových podmínek |
| colorByPatch | Logická hodnota | false | Barva podle plošky prvků |
| colorByViewFactor | Logická hodnota | false | Barva podle úhlového součinitele |
| variables | Pole | prázdné | Výsledky zobrazené na entitě, objekty s poli `type` (Řetězec, viz [Proměnné](#11-proměnné)) a `displayType` (Celé číslo) |

Hodnota `displayType` je součtem 1 (barva podle hodnoty) a 2 (deformace podle posunutí), 0 nezobrazí nic.

_Poznámka: Entity nejsou viditelné, není-li `visible` nastaveno na true._

## 6. Podmínky

### 6.1 Společná pole

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Řetězec | Ano | Typ podmínky, viz tabulky níže |
| name | Řetězec | Ano | Název podmínky |
| components | Pole | Ano | Pole objektů Component v pořadí uvedeném v tabulkách níže |
| problemTypeMask | Celé číslo | Ano | Součet kódů typů úloh, pro které podmínka platí, viz [Typy úloh](#10-typy-úloh) |
| applyOnPoint | Logická hodnota | Pouze okrajové | Podmínku lze použít na body |
| applyOnLine | Logická hodnota | Pouze okrajové | Podmínku lze použít na čáry |
| applyOnSurface | Logická hodnota | Pouze okrajové | Podmínku lze použít na povrchy |
| applyOnVolume | Logická hodnota | Pouze okrajové | Podmínku lze použít na objemy |

_Poznámka: Tato pole se nedoplní podle typu podmínky. Všechna musí být zapsána s hodnotami uvedenými v tabulkách níže._

### 6.2 Objekt Component

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Řetězec | Ano | Předepsaná proměnná, viz [Proměnné](#11-proměnné) |
| keyType | Řetězec | Ne | Veličina, na které hodnoty závisí, `var-time` |
| table | Pole | Ano | Pole objektů s poli `key` (čas v `s`) a `value` (v jednotkách proměnné), alespoň jeden |
| enabled | Logická hodnota | Ne | Složka se používá, true, není-li uvedeno. Platí pro podmínky s volitelnými složkami |
| name | Řetězec | Ne | Název složky, není-li uveden, převezme se z proměnné |
| units | Řetězec | Ne | Jednotky složky, nejsou-li uvedeny, převezmou se z proměnné. Hodnoty se nepřepočítávají |

Tabulka se vyhodnocuje stejně jako v souboru materiálu: jediná položka je konstantní hodnota, hodnoty mezi dvěma časy se lineárně interpolují a mimo tabulku se použije hodnota nejbližší položky.

### 6.3 Objekt Boundary Condition

Kromě společných polí má okrajová podmínka:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| explicit | Logická hodnota | Ano | Podmínka předepisuje hodnotu řešené proměnné |
| optional | Logická hodnota | Ano | Složky lze jednotlivě vypnout. True pouze pro `bc-displacement` |
| hasLocalDirection | Logická hodnota | Ano | Podmínka působí v lokálním směru. True pouze pro `bc-normal_displacement` a `bc-roller_displacement` |
| explicitLocalDirection | Logická hodnota | Ne | Použít `direction` místo směru daného geometrií, false, není-li uvedeno. Body vždy používají `direction` |
| direction | Vektor | Ne | Lokální směr, `[0, 0, 1]`, není-li uveden |

Sloupec **Na** uvádí entity, na které lze podmínku použít: bod (P), čára (L), povrch (S) a objem (V).

| Typ | Název | Na | explicit | problemTypeMask | Složky |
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

### 6.4 Objekt Initial Condition

Počáteční podmínka má pouze společná pole.

| Typ | Název | problemTypeMask | Složky |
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

### 6.5 Objekt Environment Condition

Podmínka prostředí má pouze společná pole.

| Typ | Název | problemTypeMask | Složky |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entity pro zobrazení výsledků

Všechny mají [společná pole](#51-společná-pole) entity. Pole `variableType` je identifikátor ze seznamu [Proměnné](#11-proměnné), pole `elementGroupIDs` uvádí entity, na kterých se výsledek vykreslí, viz [Index skupiny entit](#53-index-skupiny-entit).

| Objekt | Pole | Typ | Povinné | Popis |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Řetězec | Ano | Zobrazená proměnná |
| Vector Field | elementGroupIDs | Pole\<Celé číslo\> | Ano | Entity, na kterých se pole vykreslí |
| Vector Field | type3d | Logická hodnota | Ne | Vykreslit trojrozměrné šipky, true, není-li uvedeno |
| Scalar Field | variableType | Řetězec | Ano | Zobrazená proměnná |
| Scalar Field | elementGroupIDs | Pole\<Celé číslo\> | Ano | Entity, na kterých se pole vykreslí |
| Scalar Field | type3d | Logická hodnota | Ne | Vykreslit trojrozměrné symboly, true, není-li uvedeno |
| Scalar Field | minPointSize | Číslo | Ne | Nejmenší velikost bodu, 0, není-li uvedena |
| Scalar Field | maxPointSize | Číslo | Ne | Největší velikost bodu, 10, není-li uvedena |
| Stream Line | variableType | Řetězec | Ano | Vektorová proměnná, kterou proudnice sleduje |
| Stream Line | position | Vektor | Ano | Počáteční poloha v `m` |
| Stream Line | lineWidth | Celé číslo | Ne | Tloušťka čáry v pixelech (1-16), 1, není-li uvedena |
| Cut | plane | Objekt | Ano | Rovina řezu s poli `position` (Vektor) a `normal` (Vektor) |
| Cut | elementGroupIDs | Pole\<Celé číslo\> | Ano | Entity, které se řežou |
| Iso | variableType | Řetězec | Ano | Proměnná, ze které se plocha vytvoří |
| Iso | variableValue | Číslo | Ano | Hodnota proměnné na ploše |
| Iso | elementGroupIDs | Pole\<Celé číslo\> | Ano | Entity, ve kterých se plocha vytvoří |

## 8. Úloha

### 8.1 Objekt Problem

| Pole | Typ | Popis |
|-------|------|-------------|
| taskTree | Objekt Task | Řešené typy úloh a jejich pořadí |
| timeSolver | Objekt Time Solver | Časově závislé řešení |
| matrixSolvers | Pole | Pole objektů Matrix Solver |
| monitoringPoints | Objekt | Objekt s jediným polem `points`, pole objektů Monitoring Point |
| setup | Objekt Setup | Nastavení jednotlivých typů úloh |

### 8.2 Objekt Task

| Pole | Typ | Výchozí | Popis |
|-------|------|---------|-------------|
| problemType | Řetězec | "" | Typ úlohy, viz [Typy úloh](#10-typy-úloh). Prázdný řetězec je skupina úloh |
| children | Pole | prázdné | Pole objektů Task řešených jeden po druhém, používá je pouze skupina |
| nIterations | Celé číslo | 1 | Počet opakování skupiny |
| cvgValue | Číslo | 1e-5 | Hodnota konvergence, která předčasně ukončí opakování, při 0 proběhnou všechna opakování |

Nejvyšší úloha je skupina, typy úloh jsou jejími potomky:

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

### 8.3 Objekt Time Solver

| Pole | Typ | Výchozí | Popis |
|-------|------|---------|-------------|
| enabled | Logická hodnota | false | Řešit časově závislou úlohu |
| timeMarchApproximation | Celé číslo | 0 | 0 - centrální diference, 1 - zpětná diference, 2 - dopředná diference |
| inputStartTime | Číslo | 0 | Počáteční čas v `s` |
| inputTimeStepSize | Číslo | 0.001 | Velikost časového kroku v `s` |
| inputNTimeSteps | Celé číslo | 1 | Počet časových kroků |
| outputFrequency | Celé číslo | 1 | Výsledky se ukládají každý n-tý časový krok |
| times | Pole\<Číslo\> | jeden krok | Časy všech časových kroků v `s` |
| currentTimeStep | Celé číslo | 0 | Index aktuálního časového kroku v `times` |
| computedTime | Číslo | 0 | Poslední vypočtený čas v `s` |

### 8.4 Objekt Matrix Solver

| Pole | Typ | Výchozí | Popis |
|-------|------|---------|-------------|
| type | Celé číslo |  | 1 - metoda sdružených gradientů (CG), 2 - zobecněná metoda minimálních reziduí (GMRES) |
| nInnerIterations | Celé číslo | 10 (CG), 200 (GMRES) | Počet vnitřních iterací |
| nOuterIterations | Celé číslo | 1000 (CG), 10 (GMRES) | Počet vnějších iterací |
| solverCvgValue | Číslo | 1e-10 | Hodnota konvergence |
| outputFrequency | Celé číslo | 100 | Konvergence se zapisuje každou n-tou iteraci |

Objekt bez platného `type` se ignoruje. Řešič, který není uveden, si ponechá výchozí nastavení.

### 8.5 Objekt Monitoring Point

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| variableType | Řetězec | Ano | Monitorovaná proměnná, viz [Proměnné](#11-proměnné) |
| position | Vektor | Ano | Poloha v `m` |

### 8.6 Objekt Setup

| Objekt | Pole | Typ | Výchozí | Popis |
|--------|-------|------|---------|-------------|
|  | restart | Logická hodnota | false | Pokračovat z uložených výsledků |
| radiationSetup | resolution | Celé číslo | 200 | Rozlišení úhlových součinitelů: 100 - nízké, 200 - střední, 300 - vysoké |
| radiationSetup | viewFactorMatrixFile | Řetězec | "" | Soubor matice úhlových součinitelů |
| modalSetup | method | Celé číslo | 1 | 0 - dominantní tvar, 1 - více tvarů |
| modalSetup | nIterations | Celé číslo | 100 | Počet iterací |
| modalSetup | nModesToExtract | Celé číslo | 10 | Počet hledaných vlastních tvarů |
| modalSetup | convergenceValue | Číslo | 1e-9 | Hodnota konvergence |
| modalSetup | mode | Celé číslo | 0 | Index aktuálního tvaru |
| modalSetup | frequency | Číslo | 0 | Frekvence aktuálního tvaru v `Hz` |
| meshSetup | variables | Pole\<Řetězec\> | prázdné | Proměnné, podle kterých se síť zjemňuje |
| meshSetup | minEdgeLength | Číslo | 0 | Nejmenší délka hrany v `m` |
| meshSetup | maxEdgeLength | Číslo | 0 | Největší délka hrany v `m` |
| acousticSetup | analysisType | Celé číslo | 0 | 0 - přechodová, 1 - harmonická |
| acousticSetup | frequencyStart | Číslo | 20 | První frekvence v `Hz` |
| acousticSetup | frequencyStep | Číslo | 20 | Přírůstek frekvence v `Hz` |
| acousticSetup | nFrequencies | Celé číslo | 1 | Počet frekvencí |
| acousticSetup | referencePressure | Číslo | 2e-5 | Referenční tlak hladiny akustického tlaku v `Pa` |
| acousticSetup | frequencyIndex | Celé číslo | 0 | Index aktuální frekvence |
| particleSetup | maximumSaturation | Číslo | 0 | Nejvyšší možná koncentrace v `kg/m^3`, 0 znamená bez omezení |
| particleSetup | diffusionCoefficient | Číslo | 0 | Difuzní součinitel v `m^2/s` |
| stressSetup | transientType | Celé číslo | 0 | 0 - dynamická, 1 - kvazistatická |
| stressSetup | hhtAlpha | Číslo | 0 | Hilberův-Hughesův-Taylorův součinitel od -1/3 do 0 |
| stressSetup | lumpedMass | Logická hodnota | false | Použít soustředěnou matici hmotnosti |
| fluidSetup | turbulenceModel | Celé číslo | 0 | 0 - žádný (laminární), 1 - bez rovnic, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Číslo | 0.05 | Intenzita turbulence na přítoku od 0 do 1, používá ji k-epsilon |
| fluidSetup | interfaceTracking | Logická hodnota | false | Sledovat rozhraní dvou tekutin |

## 9. Výsledky

Model, který nebyl vyřešen, tento objekt nepotřebuje.

### 9.1 Objekt Results

| Pole | Typ | Popis |
|-------|------|-------------|
| nNodes | Celé číslo | Počet uzlů, ke kterým výsledky patří |
| nElements | Celé číslo | Počet prvků, ke kterým výsledky patří |
| variables | Pole | Pole objektů Variable |
| supportReactions | Pole | Pole objektů Support Reaction |
| appliedLoad | Vektor | Celkové působící zatížení v `N` |

Velikosti `nNodes` a `nElements` se při otevření souboru převezmou ze sítě. Proměnná, jejíž počet hodnot neodpovídá síti, se odstraní.

### 9.2 Objekt Variable

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Řetězec | Ano | Typ proměnné, viz [Proměnné](#11-proměnné) |
| applyType | Celé číslo | Ano | K čemu hodnoty patří: 1 - uzly, 2 - prvky |
| name | Řetězec | Ano | Název proměnné |
| units | Řetězec | Ano | Jednotky proměnné |
| vectors | Pole | Ano | Jeden objekt pro skalár, tři (x, y, z) pro vektor |
| data | Objekt | Ne | Nastavení zobrazení proměnné |

Každý objekt ve `vectors` má pole `name` (Řetězec), `units` (Řetězec) a `values` (Pole\<Číslo\>) s jednou hodnotou pro každý uzel nebo prvek.

Objekt `data` má pole:

| Pole | Typ | Popis |
|-------|------|-------------|
| minDisplayValue | Číslo | Nejnižší zobrazená hodnota |
| maxDisplayValue | Číslo | Nejvyšší zobrazená hodnota |
| displayValueRange | Logická hodnota | Zobrazit rozsah hodnot |
| valueRangeName | Řetězec | Název rozsahu hodnot |
| scale | Číslo | Měřítko vektorů nebo deformace |

### 9.3 Objekt Support Reaction

| Pole | Typ | Popis |
|-------|------|-------------|
| entityType | Celé číslo | Druh podpůrné entity: 1 - bod, 2 - čára, 4 - povrch, 8 - objem |
| name | Řetězec | Název podpůrné entity |
| force | Vektor | Reakční síla v `N` |

## 10. Typy úloh

| Typ | Název | Kód |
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

_Poznámka: Obecná vlnová úloha (`prb-wave`) je vyhrazena a aplikace ji nenabízí._

Kód se používá v `problemTypeMask`. Například 96 (32 + 64) znamená přenos tepla v tekutinách i přenos tepla.

## 11. Proměnné

| Typ | Název | Jednotky |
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

_Poznámka: Identifikátory `var-acoustic_particle_velocitty` a `var-heat_transfer_coefficientt` jsou součástí formátu souboru včetně svého zápisu._

## 12. Příklad

Níže je příklad ocelového čtyřstěnu s předepsanou teplotou na jedné ze stěn, připraveného pro výpočet přenosu tepla:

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

## 13. Poznámky k implementaci

**Konzistence:** Soubor se odmítne, má-li prvek neznámý typ nebo nesprávný počet uzlů, nebo obsahují-li `nodeIDs` či `elementIDs` index, který neexistuje. Neplatné indexy v `elementGroupIDs` se odstraní. Entity mohou obsahovat pouze prvky svého druhu.

**Komprese:** Soubor s příponou `.json.gz` je tentýž JSON komprimovaný pomocí gzip, obvykle přibližně na čtvrtinu velikosti. Lze ho rozbalit běžnými nástroji. Aplikace ho zapíše, je-li *Uspořádání souboru JSON* v *Nastavení aplikace* nastaveno na *Komprimované*, nebo je-li v dialogu pro uložení vybráno "Komprimované soubory modelu JSON".

**Záznamy:** Každý časový krok, mód nebo frekvence časově závislého, modálního nebo harmonického řešení se ukládá do vlastního souboru, např. `model-00000012.json`. Soubor modelu `model.json` je celý model s výsledky posledního uloženého záznamu. Model bez takového řešení je jeden soubor.

**Neznámé typy:** Kromě typů prvků se neznámý identifikátor typu neohlásí jako chyba. Nahradí se typem "none", např. `var-none`.

**Neznámý obsah:** Neznámé klíče se ignorují a při uložení modelu se ztratí.

**Pořadí klíčů:** Na pořadí klíčů nezáleží. Knihovna zapisuje všechny klíče v abecedním pořadí.
