# Špecifikácia JSON súboru modelu

## 1. Prehľad

Tento dokument popisuje JSON formát modelu. Jeden JSON objekt obsahuje jeden model: jeho sieť, entity s materiálmi a podmienkami, nastavenie riešenej úlohy a vypočítané výsledky.

Súbory majú príponu `.json` a kódovanie UTF-8.

_Poznámka: Aplikácia ukladá nové modely v tomto formáte. Modely možno uložiť aj do súborov `.rbm` (binárny) a `.ram` (textový), ktoré sú menšie a načítavajú sa rýchlejšie: v dialógu na uloženie vyberte "Súbory modelu Range" a zadajte názov súboru s príponou `.rbm` alebo `.ram`. Model otvorený z takého súboru sa ukladá v pôvodnom formáte._

## 2. Štruktúra najvyššej úrovne

JSON súbor obsahuje jediný objekt Model s nasledujúcimi kľúčmi:

| Kľúč | Typ | Popis |
|-----|------|-------------|
| name | Reťazec | Názov modelu |
| description | Reťazec | Popis modelu |
| nodes | Pole | Pole objektov Node, pozri [Sieť](#4-sieť) |
| elements | Pole | Pole objektov Element |
| points | Pole | Pole objektov Point, pozri [Entity](#5-entity) |
| lines | Pole | Pole objektov Line |
| surfaces | Pole | Pole objektov Surface |
| volumes | Pole | Pole objektov Volume |
| vectorFields | Pole | Pole objektov Vector Field, pozri [Entity na zobrazenie výsledkov](#7-entity-na-zobrazenie-výsledkov) |
| scalarFields | Pole | Pole objektov Scalar Field |
| streamLines | Pole | Pole objektov Stream Line |
| cuts | Pole | Pole objektov Cut |
| isos | Pole | Pole objektov Iso |
| data | Objekt | Zobrazovacie údaje modelu s jediným logickým poľom `selected` |
| problem | Objekt Problem | Nastavenie úlohy, pozri [Úloha](#8-úloha) |
| results | Objekt Results | Vypočítané výsledky, pozri [Výsledky](#9-výsledky) |
| surfaceNeighbors | Pole | Susedia povrchových prvkov, pozri [Susedia prvkov](#43-susedia-prvkov) |
| volumeNeighbors | Pole | Susedia objemových prvkov |

Súbor neobsahuje verziu formátu.

## 3. Konvencie

**Nepovinné kľúče:** Kľúč, ktorý nie je uvedený alebo má hodnotu iného typu, si ponechá predvolenú hodnotu. Vždy musia byť uvedené iba `nodes` a `elements`. Polia označené v tabuľkách nižšie ako povinné sú tie, bez ktorých objekt nemožno použiť.

**Indexy:** Uzly, prvky a entity nemajú vlastný identifikátor. Odkazuje sa na ne ich poradím v poli, počínajúc od 0.

**Vektor:** Pole presne 3 čísel `[x, y, z]`.

**Čísla, ktoré nie sú konečné:** JSON ich nedokáže vyjadriť, ukladajú sa ako reťazce "nan", "inf" a "-inf".

**Celé čísla:** Počty a indexy musia byť celé nezáporné čísla. Ak je v poli indexov neplatná čo i len jedna položka, ignoruje sa celé pole.

**Jednotky:** Všetky hodnoty sú v jednotkách SI, súradnice sú v `m`.

**Číselné kódy:** Niektoré voľby sa ukladajú ako čísla, nie ako názvy. Neznámy kód sa ignoruje a použije sa predvolená hodnota.

## 4. Sieť

### 4.1 Objekt Node

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| x | Číslo | Áno | Súradnica X v `m` |
| y | Číslo | Áno | Súradnica Y v `m` |
| z | Číslo | Áno | Súradnica Z v `m` |

### 4.2 Objekt Element

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Reťazec | Áno | Typ prvku, pozri tabuľku nižšie |
| nodeIDs | Pole\<Celé číslo\> | Áno | Indexy uzlov prvku, ich počet musí zodpovedať typu prvku |

| Typ | Entita | Uzly | Popis |
|------|--------|-------|-------------|
| `elem-point` | Bod | 1 | Bod |
| `elem-truss1` | Čiara | 2 | Lineárna čiara |
| `elem-truss2` | Čiara | 3 | Kvadratická čiara: dva konce a stred |
| `elem-triangle1` | Povrch | 3 | Lineárny trojuholník |
| `elem-triangle2` | Povrch | 6 | Kvadratický trojuholník: tri vrcholy a stredy hrán 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Povrch | 4 | Lineárny štvoruholník |
| `elem-tetrahedron1` | Objem | 4 | Lineárny štvorsten |
| `elem-tetrahedron2` | Objem | 10 | Kvadratický štvorsten: štyri vrcholy a stredy hrán 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Identifikátory `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` a `elem-hexahedron1` sú vyhradené pre prvky, ktoré nie sú implementované.

_Poznámka: Identifikátor lineárneho štvoruholníka sa píše `elem-1uadrilateral1`. Tento zápis je súčasťou formátu súboru, `elem-quadrilateral1` nie je rozpoznaný._

### 4.3 Susedia prvkov

`surfaceNeighbors` a `volumeNeighbors` obsahujú pre každý prvok modelu jedno pole indexov prvkov v poradí podľa `elements`. Prvky iných druhov majú prázdne pole. Dva prvky sú susedia, ak majú spoločnú hranu (povrchové prvky) alebo stenu (objemové prvky).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Oba kľúče možno vynechať, susedia sa potom vypočítajú pri otvorení súboru. To isté platí, ak zoznamy nezodpovedajú prvkom.

## 5. Entity

### 5.1 Spoločné polia

Všetky entity vrátane entít na zobrazenie výsledkov majú tieto polia:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| name | Reťazec | Nie | Názov entity |
| data | Objekt Display Data | Nie | Vlastnosti zobrazenia |

### 5.2 Objekty Point, Line, Surface a Volume

Tieto entity sa skladajú z prvkov. Okrem spoločných polí majú:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| elementIDs | Pole\<Celé číslo\> | Áno | Indexy prvkov, ktoré tvoria entitu |
| material | Objekt Material | Nie | Materiál, pozri [Špecifikácia JSON súboru materiálu](general_Material_JSON_specification.md) |
| boundaryConditions | Pole | Nie | Pole objektov Boundary Condition |
| initialConditions | Pole | Nie | Pole objektov Initial Condition |
| environmentConditions | Pole | Nie | Pole objektov Environment Condition |

Entita má najviac jednu podmienku každého typu. Ak sa typ opakuje, použije sa posledná.

Ak `environmentConditions` nie je uvedené, entita dostane predvolené gravitačné zrýchlenie a teplotu. Prázdne pole znamená, že entita nemá žiadne podmienky prostredia.

Každý druh entity okrem objemu má jednu geometrickú vlastnosť:

| Entita | Pole | Typ | Popis |
|--------|-------|------|-------------|
| Bod | volume | Číslo | Objem bodu v `m^3` |
| Čiara | crossArea | Číslo | Plocha prierezu čiary v `m^2` |
| Povrch | thickness | Číslo | Hrúbka povrchu v `m` |

### 5.3 Index skupiny entít

Polia s názvom `elementGroupIDs` odkazujú na entity spoločným indexom. Najprv sa číslujú všetky body, potom čiary, povrchy a objemy. V modeli s 1 bodom, 0 čiarami a 3 povrchmi má prvý povrch index 1 a prvý objem index 4.

### 5.4 Objekt Display Data

| Pole | Typ | Predvolené | Popis |
|-------|------|---------|-------------|
| visible | Logická hodnota | false | Entita je zobrazená |
| selected | Logická hodnota | false | Entita je vybraná |
| color | Pole\<Celé číslo\> | náhodná | Červená, zelená, modrá a alfa (0-255), presne 4 čísla |
| drawWire | Logická hodnota | false | Vykresliť ako drôtený model |
| drawEdges | Logická hodnota | false | Vykresliť hrany prvkov |
| drawNodes | Logická hodnota | false | Vykresliť uzly prvkov |
| drawElementNumbers | Logická hodnota | false | Vykresliť čísla prvkov |
| drawNodeNumbers | Logická hodnota | false | Vykresliť čísla uzlov |
| drawArrowHeads | Logická hodnota | false | Vykresliť hroty šípok |
| drawEqualArrowLength | Logická hodnota | false | Vykresliť šípky rovnakej dĺžky |
| drawArrowFrom | Logická hodnota | true | Šípky smerujú od uzla, inak smerujú k nemu |
| drawBoundaryConditions | Logická hodnota | false | Vykresliť symboly okrajových podmienok |
| colorByPatch | Logická hodnota | false | Farba podľa plôšky prvkov |
| colorByViewFactor | Logická hodnota | false | Farba podľa uhlového súčiniteľa |
| variables | Pole | prázdne | Výsledky zobrazené na entite, objekty s poľami `type` (Reťazec, pozri [Premenné](#11-premenné)) a `displayType` (Celé číslo) |

Hodnota `displayType` je súčtom 1 (farba podľa hodnoty) a 2 (deformácia podľa posunutia), 0 nezobrazí nič.

_Poznámka: Entity nie sú viditeľné, ak `visible` nie je nastavené na true._

## 6. Podmienky

### 6.1 Spoločné polia

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Reťazec | Áno | Typ podmienky, pozri tabuľky nižšie |
| name | Reťazec | Áno | Názov podmienky |
| components | Pole | Áno | Pole objektov Component v poradí uvedenom v tabuľkách nižšie |
| problemTypeMask | Celé číslo | Áno | Súčet kódov typov úloh, pre ktoré podmienka platí, pozri [Typy úloh](#10-typy-úloh) |
| applyOnPoint | Logická hodnota | Iba okrajové | Podmienku možno použiť na body |
| applyOnLine | Logická hodnota | Iba okrajové | Podmienku možno použiť na čiary |
| applyOnSurface | Logická hodnota | Iba okrajové | Podmienku možno použiť na povrchy |
| applyOnVolume | Logická hodnota | Iba okrajové | Podmienku možno použiť na objemy |

_Poznámka: Tieto polia sa nedoplnia podľa typu podmienky. Všetky musia byť zapísané s hodnotami uvedenými v tabuľkách nižšie._

### 6.2 Objekt Component

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Reťazec | Áno | Predpísaná premenná, pozri [Premenné](#11-premenné) |
| keyType | Reťazec | Nie | Veličina, od ktorej hodnoty závisia, `var-time` |
| table | Pole | Áno | Pole objektov s poľami `key` (čas v `s`) a `value` (v jednotkách premennej), aspoň jeden |
| enabled | Logická hodnota | Nie | Zložka sa používa, true, ak nie je uvedené. Platí pre podmienky s voliteľnými zložkami |
| name | Reťazec | Nie | Názov zložky, ak nie je uvedený, prevezme sa z premennej |
| units | Reťazec | Nie | Jednotky zložky, ak nie sú uvedené, prevezmú sa z premennej. Hodnoty sa neprepočítavajú |

Tabuľka sa vyhodnocuje rovnako ako v súbore materiálu: jediná položka je konštantná hodnota, hodnoty medzi dvoma časmi sa lineárne interpolujú a mimo tabuľky sa použije hodnota najbližšej položky.

### 6.3 Objekt Boundary Condition

Okrem spoločných polí má okrajová podmienka:

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| explicit | Logická hodnota | Áno | Podmienka predpisuje hodnotu riešenej premennej |
| optional | Logická hodnota | Áno | Zložky možno jednotlivo vypnúť. True iba pre `bc-displacement` |
| hasLocalDirection | Logická hodnota | Áno | Podmienka pôsobí v lokálnom smere. True iba pre `bc-normal_displacement` a `bc-roller_displacement` |
| explicitLocalDirection | Logická hodnota | Nie | Použiť `direction` namiesto smeru daného geometriou, false, ak nie je uvedené. Body vždy používajú `direction` |
| direction | Vektor | Nie | Lokálny smer, `[0, 0, 1]`, ak nie je uvedený |

Stĺpec **Na** uvádza entity, na ktoré možno podmienku použiť: bod (P), čiara (L), povrch (S) a objem (V).

| Typ | Názov | Na | explicit | problemTypeMask | Zložky |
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

Počiatočná podmienka má iba spoločné polia.

| Typ | Názov | problemTypeMask | Zložky |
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

Podmienka prostredia má iba spoločné polia.

| Typ | Názov | problemTypeMask | Zložky |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entity na zobrazenie výsledkov

Všetky majú [spoločné polia](#51-spoločné-polia) entity. Pole `variableType` je identifikátor zo zoznamu [Premenné](#11-premenné), pole `elementGroupIDs` uvádza entity, na ktorých sa výsledok vykreslí, pozri [Index skupiny entít](#53-index-skupiny-entít).

| Objekt | Pole | Typ | Povinné | Popis |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Reťazec | Áno | Zobrazená premenná |
| Vector Field | elementGroupIDs | Pole\<Celé číslo\> | Áno | Entity, na ktorých sa pole vykreslí |
| Vector Field | type3d | Logická hodnota | Nie | Vykresliť trojrozmerné šípky, true, ak nie je uvedené |
| Scalar Field | variableType | Reťazec | Áno | Zobrazená premenná |
| Scalar Field | elementGroupIDs | Pole\<Celé číslo\> | Áno | Entity, na ktorých sa pole vykreslí |
| Scalar Field | type3d | Logická hodnota | Nie | Vykresliť trojrozmerné symboly, true, ak nie je uvedené |
| Scalar Field | minPointSize | Číslo | Nie | Najmenšia veľkosť bodu, 0, ak nie je uvedená |
| Scalar Field | maxPointSize | Číslo | Nie | Najväčšia veľkosť bodu, 10, ak nie je uvedená |
| Stream Line | variableType | Reťazec | Áno | Vektorová premenná, ktorú prúdnica sleduje |
| Stream Line | position | Vektor | Áno | Začiatočná poloha v `m` |
| Stream Line | lineWidth | Celé číslo | Nie | Hrúbka čiary v pixeloch (1-16), 1, ak nie je uvedená |
| Cut | plane | Objekt | Áno | Rovina rezu s poľami `position` (Vektor) a `normal` (Vektor) |
| Cut | elementGroupIDs | Pole\<Celé číslo\> | Áno | Entity, ktoré sa režú |
| Iso | variableType | Reťazec | Áno | Premenná, z ktorej sa plocha vytvorí |
| Iso | variableValue | Číslo | Áno | Hodnota premennej na ploche |
| Iso | elementGroupIDs | Pole\<Celé číslo\> | Áno | Entity, v ktorých sa plocha vytvorí |

## 8. Úloha

### 8.1 Objekt Problem

| Pole | Typ | Popis |
|-------|------|-------------|
| taskTree | Objekt Task | Riešené typy úloh a ich poradie |
| timeSolver | Objekt Time Solver | Časovo závislé riešenie |
| matrixSolvers | Pole | Pole objektov Matrix Solver |
| monitoringPoints | Objekt | Objekt s jediným poľom `points`, pole objektov Monitoring Point |
| setup | Objekt Setup | Nastavenia jednotlivých typov úloh |

### 8.2 Objekt Task

| Pole | Typ | Predvolené | Popis |
|-------|------|---------|-------------|
| problemType | Reťazec | "" | Typ úlohy, pozri [Typy úloh](#10-typy-úloh). Prázdny reťazec je skupina úloh |
| children | Pole | prázdne | Pole objektov Task riešených jeden po druhom, používa ho iba skupina |
| nIterations | Celé číslo | 1 | Počet opakovaní skupiny |
| cvgValue | Číslo | 1e-5 | Hodnota konvergencie, ktorá predčasne ukončí opakovanie, pri 0 prebehnú všetky opakovania |

Najvyššia úloha je skupina, typy úloh sú jej potomkovia:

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

| Pole | Typ | Predvolené | Popis |
|-------|------|---------|-------------|
| enabled | Logická hodnota | false | Riešiť časovo závislú úlohu |
| timeMarchApproximation | Celé číslo | 0 | 0 - centrálna diferencia, 1 - spätná diferencia, 2 - dopredná diferencia |
| inputStartTime | Číslo | 0 | Začiatočný čas v `s` |
| inputTimeStepSize | Číslo | 0.001 | Veľkosť časového kroku v `s` |
| inputNTimeSteps | Celé číslo | 1 | Počet časových krokov |
| outputFrequency | Celé číslo | 1 | Výsledky sa ukladajú každý n-tý časový krok |
| times | Pole\<Číslo\> | jeden krok | Časy všetkých časových krokov v `s` |
| currentTimeStep | Celé číslo | 0 | Index aktuálneho časového kroku v `times` |
| computedTime | Číslo | 0 | Posledný vypočítaný čas v `s` |

### 8.4 Objekt Matrix Solver

| Pole | Typ | Predvolené | Popis |
|-------|------|---------|-------------|
| type | Celé číslo |  | 1 - metóda združených gradientov (CG), 2 - zovšeobecnená metóda minimálnych rezíduí (GMRES) |
| nInnerIterations | Celé číslo | 10 (CG), 200 (GMRES) | Počet vnútorných iterácií |
| nOuterIterations | Celé číslo | 1000 (CG), 10 (GMRES) | Počet vonkajších iterácií |
| solverCvgValue | Číslo | 1e-10 | Hodnota konvergencie |
| outputFrequency | Celé číslo | 100 | Konvergencia sa zapisuje každú n-tú iteráciu |

Objekt bez platného `type` sa ignoruje. Riešič, ktorý nie je uvedený, si ponechá predvolené nastavenie.

### 8.5 Objekt Monitoring Point

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| variableType | Reťazec | Áno | Monitorovaná premenná, pozri [Premenné](#11-premenné) |
| position | Vektor | Áno | Poloha v `m` |

### 8.6 Objekt Setup

| Objekt | Pole | Typ | Predvolené | Popis |
|--------|-------|------|---------|-------------|
|  | restart | Logická hodnota | false | Pokračovať z uložených výsledkov |
| radiationSetup | resolution | Celé číslo | 200 | Rozlíšenie uhlových súčiniteľov: 100 - nízke, 200 - stredné, 300 - vysoké |
| radiationSetup | viewFactorMatrixFile | Reťazec | "" | Súbor matice uhlových súčiniteľov |
| modalSetup | method | Celé číslo | 1 | 0 - dominantný tvar, 1 - viac tvarov |
| modalSetup | nIterations | Celé číslo | 100 | Počet iterácií |
| modalSetup | nModesToExtract | Celé číslo | 10 | Počet hľadaných vlastných tvarov |
| modalSetup | convergenceValue | Číslo | 1e-9 | Hodnota konvergencie |
| modalSetup | mode | Celé číslo | 0 | Index aktuálneho tvaru |
| modalSetup | frequency | Číslo | 0 | Frekvencia aktuálneho tvaru v `Hz` |
| meshSetup | variables | Pole\<Reťazec\> | prázdne | Premenné, podľa ktorých sa sieť zjemňuje |
| meshSetup | minEdgeLength | Číslo | 0 | Najmenšia dĺžka hrany v `m` |
| meshSetup | maxEdgeLength | Číslo | 0 | Najväčšia dĺžka hrany v `m` |
| acousticSetup | analysisType | Celé číslo | 0 | 0 - prechodová, 1 - harmonická |
| acousticSetup | frequencyStart | Číslo | 20 | Prvá frekvencia v `Hz` |
| acousticSetup | frequencyStep | Číslo | 20 | Prírastok frekvencie v `Hz` |
| acousticSetup | nFrequencies | Celé číslo | 1 | Počet frekvencií |
| acousticSetup | referencePressure | Číslo | 2e-5 | Referenčný tlak hladiny akustického tlaku v `Pa` |
| acousticSetup | frequencyIndex | Celé číslo | 0 | Index aktuálnej frekvencie |
| particleSetup | maximumSaturation | Číslo | 0 | Najvyššia možná koncentrácia v `kg/m^3`, 0 znamená bez obmedzenia |
| particleSetup | diffusionCoefficient | Číslo | 0 | Difúzny súčiniteľ v `m^2/s` |
| stressSetup | transientType | Celé číslo | 0 | 0 - dynamická, 1 - kvázistatická |
| stressSetup | hhtAlpha | Číslo | 0 | Hilberov-Hughesov-Taylorov súčiniteľ od -1/3 do 0 |
| stressSetup | lumpedMass | Logická hodnota | false | Použiť sústredenú maticu hmotnosti |
| fluidSetup | turbulenceModel | Celé číslo | 0 | 0 - žiadny (laminárne), 1 - bez rovníc, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Číslo | 0.05 | Intenzita turbulencie na prítoku od 0 do 1, používa ju k-epsilon |
| fluidSetup | interfaceTracking | Logická hodnota | false | Sledovať rozhranie dvoch tekutín |

## 9. Výsledky

Model, ktorý nebol vyriešený, tento objekt nepotrebuje.

### 9.1 Objekt Results

| Pole | Typ | Popis |
|-------|------|-------------|
| nNodes | Celé číslo | Počet uzlov, ku ktorým výsledky patria |
| nElements | Celé číslo | Počet prvkov, ku ktorým výsledky patria |
| variables | Pole | Pole objektov Variable |
| supportReactions | Pole | Pole objektov Support Reaction |
| appliedLoad | Vektor | Celkové pôsobiace zaťaženie v `N` |

Veľkosti `nNodes` a `nElements` sa pri otvorení súboru preberú zo siete. Premenná, ktorej počet hodnôt nezodpovedá sieti, sa odstráni.

### 9.2 Objekt Variable

| Pole | Typ | Povinné | Popis |
|-------|------|----------|-------------|
| type | Reťazec | Áno | Typ premennej, pozri [Premenné](#11-premenné) |
| applyType | Celé číslo | Áno | K čomu hodnoty patria: 1 - uzly, 2 - prvky |
| name | Reťazec | Áno | Názov premennej |
| units | Reťazec | Áno | Jednotky premennej |
| vectors | Pole | Áno | Jeden objekt pre skalár, tri (x, y, z) pre vektor |
| data | Objekt | Nie | Nastavenie zobrazenia premennej |

Každý objekt v `vectors` má polia `name` (Reťazec), `units` (Reťazec) a `values` (Pole\<Číslo\>) s jednou hodnotou pre každý uzol alebo prvok.

Objekt `data` má polia:

| Pole | Typ | Popis |
|-------|------|-------------|
| minDisplayValue | Číslo | Najnižšia zobrazená hodnota |
| maxDisplayValue | Číslo | Najvyššia zobrazená hodnota |
| displayValueRange | Logická hodnota | Zobraziť rozsah hodnôt |
| valueRangeName | Reťazec | Názov rozsahu hodnôt |
| scale | Číslo | Mierka vektorov alebo deformácie |

### 9.3 Objekt Support Reaction

| Pole | Typ | Popis |
|-------|------|-------------|
| entityType | Celé číslo | Druh podpornej entity: 1 - bod, 2 - čiara, 4 - povrch, 8 - objem |
| name | Reťazec | Názov podpornej entity |
| force | Vektor | Reakčná sila v `N` |

## 10. Typy úloh

| Typ | Názov | Kód |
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

_Poznámka: Všeobecná vlnová úloha (`prb-wave`) je vyhradená a aplikácia ju neponúka._

Kód sa používa v `problemTypeMask`. Napríklad 96 (32 + 64) znamená prenos tepla v tekutinách aj prenos tepla.

## 11. Premenné

| Typ | Názov | Jednotky |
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

_Poznámka: Identifikátory `var-acoustic_particle_velocitty` a `var-heat_transfer_coefficientt` sú súčasťou formátu súboru vrátane ich zápisu._

## 12. Príklad

Nižšie je príklad oceľového štvorstena s predpísanou teplotou na jednej zo stien, pripraveného na výpočet prenosu tepla:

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

## 13. Implementačné poznámky

**Konzistentnosť:** Súbor sa odmietne, ak má prvok neznámy typ alebo nesprávny počet uzlov, alebo ak `nodeIDs` či `elementIDs` obsahujú index, ktorý neexistuje. Neplatné indexy v `elementGroupIDs` sa odstránia. Entity môžu obsahovať iba prvky svojho druhu.

**Kompresia:** Súbor s príponou `.json.gz` je ten istý JSON komprimovaný pomocou gzip, zvyčajne približne na štvrtinu veľkosti. Možno ho rozbaliť bežnými nástrojmi. Aplikácia ho zapíše, ak je *Usporiadanie súboru JSON* v *Nastaveniach aplikácie* nastavené na *Komprimované*, alebo ak je v dialógu na uloženie vybrané "Komprimované súbory modelu JSON".

**Záznamy:** Každý časový krok, mód alebo frekvencia časovo závislého, modálneho alebo harmonického riešenia sa ukladá do vlastného súboru, napr. `model-00000012.json`. Súbor modelu `model.json` je celý model s výsledkami posledného uloženého záznamu. Model bez takéhoto riešenia je jeden súbor.

**Neznáme typy:** Okrem typov prvkov sa neznámy identifikátor typu neohlási ako chyba. Nahradí sa typom "none", napr. `var-none`.

**Neznámy obsah:** Neznáme kľúče sa ignorujú a pri uložení modelu sa stratia.

**Poradie kľúčov:** Na poradí kľúčov nezáleží. Knižnica zapisuje všetky kľúče v abecednom poradí.
