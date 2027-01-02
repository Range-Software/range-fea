# Specifica del file JSON del modello

## 1. Panoramica

Questo documento descrive il formato JSON di un modello. Un oggetto JSON contiene un modello: la sua mesh, le sue entità con materiali e condizioni, l'impostazione del problema da risolvere e i risultati calcolati.

I file hanno estensione `.json` e codifica UTF-8.

_Nota: L'applicazione salva i nuovi modelli in questo formato. I modelli possono essere salvati anche nei file `.rbm` (binario) e `.ram` (testo), che sono più piccoli e più veloci da leggere: selezionare "File di modello Range" nella finestra di salvataggio e assegnare al nome del file l'estensione `.rbm` o `.ram`. Un modello aperto da un file di questo tipo viene salvato nel suo formato originale._

## 2. Struttura di primo livello

Il file JSON contiene un unico oggetto Model con le seguenti chiavi:

| Chiave | Tipo | Descrizione |
|-----|------|-------------|
| name | Stringa | Nome del modello |
| description | Stringa | Descrizione del modello |
| nodes | Array | Array di oggetti Node, vedere [Mesh](#4-mesh) |
| elements | Array | Array di oggetti Element |
| points | Array | Array di oggetti Point, vedere [Entità](#5-entità) |
| lines | Array | Array di oggetti Line |
| surfaces | Array | Array di oggetti Surface |
| volumes | Array | Array di oggetti Volume |
| vectorFields | Array | Array di oggetti Vector Field, vedere [Entità di visualizzazione dei risultati](#7-entità-di-visualizzazione-dei-risultati) |
| scalarFields | Array | Array di oggetti Scalar Field |
| streamLines | Array | Array di oggetti Stream Line |
| cuts | Array | Array di oggetti Cut |
| isos | Array | Array di oggetti Iso |
| data | Oggetto | Dati di visualizzazione del modello con un unico campo booleano `selected` |
| problem | Oggetto Problem | Impostazione del problema, vedere [Problema](#8-problema) |
| results | Oggetto Results | Risultati calcolati, vedere [Risultati](#9-risultati) |
| surfaceNeighbors | Array | Vicini degli elementi di superficie, vedere [Vicini degli elementi](#43-vicini-degli-elementi) |
| volumeNeighbors | Array | Vicini degli elementi di volume |

Il file non contiene la versione del formato.

## 3. Convenzioni

**Chiavi facoltative:** Una chiave omessa, o con un valore di tipo diverso, mantiene il valore predefinito. Solo `nodes` ed `elements` devono essere sempre presenti. I campi indicati come obbligatori nelle tabelle seguenti sono quelli senza i quali l'oggetto non è utilizzabile.

**Indici:** Nodi, elementi ed entità non hanno un identificatore proprio. Vi si fa riferimento tramite la loro posizione nell'array, a partire da 0.

**Vettore:** Un array di esattamente 3 numeri `[x, y, z]`.

**Numeri non finiti:** JSON non può rappresentarli, vengono salvati come stringhe "nan", "inf" e "-inf".

**Numeri interi:** Le quantità e gli indici devono essere numeri interi non negativi. Se anche una sola voce di un array di indici non è valida, viene ignorato l'intero array.

**Unità:** Tutti i valori sono in unità SI, le coordinate sono in `m`.

**Codici numerici:** Alcune opzioni sono salvate come numeri e non come nomi. Un codice sconosciuto viene ignorato e si usa il valore predefinito.

## 4. Mesh

### 4.1 Oggetto Node

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| x | Numero | Sì | Coordinata X in `m` |
| y | Numero | Sì | Coordinata Y in `m` |
| z | Numero | Sì | Coordinata Z in `m` |

### 4.2 Oggetto Element

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| type | Stringa | Sì | Tipo di elemento, vedere la tabella seguente |
| nodeIDs | Array\<Intero\> | Sì | Indici dei nodi dell'elemento, il loro numero deve corrispondere al tipo di elemento |

| Tipo | Entità | Nodi | Descrizione |
|------|--------|-------|-------------|
| `elem-point` | Punto | 1 | Punto |
| `elem-truss1` | Linea | 2 | Linea lineare |
| `elem-truss2` | Linea | 3 | Linea quadratica: due estremi e il punto medio |
| `elem-triangle1` | Superficie | 3 | Triangolo lineare |
| `elem-triangle2` | Superficie | 6 | Triangolo quadratico: tre vertici e punti medi degli spigoli 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Superficie | 4 | Quadrilatero lineare |
| `elem-tetrahedron1` | Volume | 4 | Tetraedro lineare |
| `elem-tetrahedron2` | Volume | 10 | Tetraedro quadratico: quattro vertici e punti medi degli spigoli 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Gli identificatori `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` ed `elem-hexahedron1` sono riservati a elementi non implementati.

_Nota: L'identificatore del quadrilatero lineare si scrive `elem-1uadrilateral1`. Questa grafia fa parte del formato del file, `elem-quadrilateral1` non viene riconosciuto._

### 4.3 Vicini degli elementi

`surfaceNeighbors` e `volumeNeighbors` contengono un array di indici di elementi per ogni elemento del modello, nell'ordine di `elements`. Gli elementi di altro genere hanno un array vuoto. Due elementi sono vicini se condividono uno spigolo (elementi di superficie) o una faccia (elementi di volume).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Entrambe le chiavi possono essere omesse, i vicini vengono allora calcolati all'apertura del file. Lo stesso vale se gli elenchi non corrispondono agli elementi.

## 5. Entità

### 5.1 Campi comuni

Tutte le entità, comprese quelle di visualizzazione dei risultati, hanno questi campi:

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| name | Stringa | No | Nome dell'entità |
| data | Oggetto Display Data | No | Proprietà di visualizzazione |

### 5.2 Oggetti Point, Line, Surface e Volume

Queste entità sono composte da elementi. Oltre ai campi comuni hanno:

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| elementIDs | Array\<Intero\> | Sì | Indici degli elementi che formano l'entità |
| material | Oggetto Material | No | Materiale, vedere [Specifica del file JSON del materiale](general_Material_JSON_specification.md) |
| boundaryConditions | Array | No | Array di oggetti Boundary Condition |
| initialConditions | Array | No | Array di oggetti Initial Condition |
| environmentConditions | Array | No | Array di oggetti Environment Condition |

Un'entità ha al massimo una condizione di ciascun tipo. Se un tipo è ripetuto, si usa l'ultima.

Se `environmentConditions` è omesso, l'entità riceve l'accelerazione di gravità e la temperatura predefinite. Un array vuoto indica che non ci sono condizioni ambientali.

Ogni genere di entità, tranne il volume, ha una proprietà geometrica:

| Entità | Campo | Tipo | Descrizione |
|--------|-------|------|-------------|
| Punto | volume | Numero | Volume del punto in `m^3` |
| Linea | crossArea | Numero | Area della sezione trasversale della linea in `m^2` |
| Superficie | thickness | Numero | Spessore della superficie in `m` |

### 5.3 Indice del gruppo di entità

I campi denominati `elementGroupIDs` fanno riferimento alle entità tramite un indice comune. Si contano prima tutti i punti, poi le linee, le superfici e i volumi. In un modello con 1 punto, 0 linee e 3 superfici, la prima superficie ha indice 1 e il primo volume ha indice 4.

### 5.4 Oggetto Display Data

| Campo | Tipo | Predefinito | Descrizione |
|-------|------|---------|-------------|
| visible | Booleano | false | L'entità è visualizzata |
| selected | Booleano | false | L'entità è selezionata |
| color | Array\<Intero\> | casuale | Rosso, verde, blu e alfa (0-255), esattamente 4 numeri |
| drawWire | Booleano | false | Disegna come wireframe |
| drawEdges | Booleano | false | Disegna gli spigoli degli elementi |
| drawNodes | Booleano | false | Disegna i nodi degli elementi |
| drawElementNumbers | Booleano | false | Disegna i numeri degli elementi |
| drawNodeNumbers | Booleano | false | Disegna i numeri dei nodi |
| drawArrowHeads | Booleano | false | Disegna le punte delle frecce |
| drawEqualArrowLength | Booleano | false | Disegna le frecce con uguale lunghezza |
| drawArrowFrom | Booleano | true | Le frecce partono dal nodo, altrimenti puntano verso di esso |
| drawBoundaryConditions | Booleano | false | Disegna i simboli delle condizioni al contorno |
| colorByPatch | Booleano | false | Colore in base alla porzione di elementi |
| colorByViewFactor | Booleano | false | Colore in base al fattore di vista |
| variables | Array | vuoto | Risultati visualizzati sull'entità, oggetti con i campi `type` (Stringa, vedere [Variabili](#11-variabili)) e `displayType` (Intero) |

Il valore `displayType` è la somma di 1 (colore in base al valore) e 2 (deformazione in base allo spostamento), 0 non visualizza nulla.

_Nota: Le entità non sono visibili a meno che `visible` non sia impostato su true._

## 6. Condizioni

### 6.1 Campi comuni

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| type | Stringa | Sì | Tipo di condizione, vedere le tabelle seguenti |
| name | Stringa | Sì | Nome della condizione |
| components | Array | Sì | Array di oggetti Component, nell'ordine indicato nelle tabelle seguenti |
| problemTypeMask | Intero | Sì | Somma dei codici dei tipi di problemi a cui si applica la condizione, vedere [Tipi di problemi](#10-tipi-di-problemi) |
| applyOnPoint | Booleano | Solo contorno | La condizione può essere applicata ai punti |
| applyOnLine | Booleano | Solo contorno | La condizione può essere applicata alle linee |
| applyOnSurface | Booleano | Solo contorno | La condizione può essere applicata alle superfici |
| applyOnVolume | Booleano | Solo contorno | La condizione può essere applicata ai volumi |

_Nota: Questi campi non vengono completati in base al tipo di condizione. Devono essere scritti tutti con i valori indicati nelle tabelle seguenti._

### 6.2 Oggetto Component

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| type | Stringa | Sì | Variabile prescritta, vedere [Variabili](#11-variabili) |
| keyType | Stringa | No | Grandezza da cui dipendono i valori, `var-time` |
| table | Array | Sì | Array di oggetti con i campi `key` (tempo in `s`) e `value` (nelle unità della variabile), almeno uno |
| enabled | Booleano | No | La componente viene usata, true se omesso. Si applica alle condizioni con componenti facoltative |
| name | Stringa | No | Nome della componente, se omesso è ripreso dalla variabile |
| units | Stringa | No | Unità della componente, se omesse sono riprese dalla variabile. I valori non vengono convertiti |

La tabella viene valutata come nel file del materiale: una sola voce è un valore costante, i valori tra due istanti sono interpolati linearmente e fuori dalla tabella si usa il valore della voce più vicina.

### 6.3 Oggetto Boundary Condition

Oltre ai campi comuni, una condizione al contorno ha:

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| explicit | Booleano | Sì | La condizione prescrive il valore della variabile risolta |
| optional | Booleano | Sì | Le componenti possono essere disattivate una per una. True solo per `bc-displacement` |
| hasLocalDirection | Booleano | Sì | La condizione agisce in una direzione locale. True solo per `bc-normal_displacement` e `bc-roller_displacement` |
| explicitLocalDirection | Booleano | No | Usa `direction` invece della direzione data dalla geometria, false se omesso. I punti usano sempre `direction` |
| direction | Vettore | No | Direzione locale, `[0, 0, 1]` se omessa |

La colonna **Su** elenca le entità a cui può essere applicata la condizione: punto (P), linea (L), superficie (S) e volume (V).

| Tipo | Nome | Su | explicit | problemTypeMask | Componenti |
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

### 6.4 Oggetto Initial Condition

Una condizione iniziale ha solo i campi comuni.

| Tipo | Nome | problemTypeMask | Componenti |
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

### 6.5 Oggetto Environment Condition

Una condizione ambientale ha solo i campi comuni.

| Tipo | Nome | problemTypeMask | Componenti |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entità di visualizzazione dei risultati

Tutte hanno i [campi comuni](#51-campi-comuni) di un'entità. Il campo `variableType` è un identificatore dell'elenco [Variabili](#11-variabili), il campo `elementGroupIDs` elenca le entità su cui viene disegnato il risultato, vedere [Indice del gruppo di entità](#53-indice-del-gruppo-di-entità).

| Oggetto | Campo | Tipo | Obbligatorio | Descrizione |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Stringa | Sì | Variabile visualizzata |
| Vector Field | elementGroupIDs | Array\<Intero\> | Sì | Entità su cui viene disegnato il campo |
| Vector Field | type3d | Booleano | No | Disegna frecce tridimensionali, true se omesso |
| Scalar Field | variableType | Stringa | Sì | Variabile visualizzata |
| Scalar Field | elementGroupIDs | Array\<Intero\> | Sì | Entità su cui viene disegnato il campo |
| Scalar Field | type3d | Booleano | No | Disegna simboli tridimensionali, true se omesso |
| Scalar Field | minPointSize | Numero | No | Dimensione minima del punto, 0 se omessa |
| Scalar Field | maxPointSize | Numero | No | Dimensione massima del punto, 10 se omessa |
| Stream Line | variableType | Stringa | Sì | Variabile vettoriale seguita dalla linea |
| Stream Line | position | Vettore | Sì | Posizione iniziale in `m` |
| Stream Line | lineWidth | Intero | No | Spessore della linea in pixel (1-16), 1 se omesso |
| Cut | plane | Oggetto | Sì | Piano di sezione con i campi `position` (Vettore) e `normal` (Vettore) |
| Cut | elementGroupIDs | Array\<Intero\> | Sì | Entità che vengono sezionate |
| Iso | variableType | Stringa | Sì | Variabile da cui viene costruita la superficie |
| Iso | variableValue | Numero | Sì | Valore della variabile sulla superficie |
| Iso | elementGroupIDs | Array\<Intero\> | Sì | Entità in cui viene costruita la superficie |

## 8. Problema

### 8.1 Oggetto Problem

| Campo | Tipo | Descrizione |
|-------|------|-------------|
| taskTree | Oggetto Task | Tipi di problemi da risolvere e loro ordine |
| timeSolver | Oggetto Time Solver | Soluzione dipendente dal tempo |
| matrixSolvers | Array | Array di oggetti Matrix Solver |
| monitoringPoints | Oggetto | Oggetto con un unico campo `points`, un array di oggetti Monitoring Point |
| setup | Oggetto Setup | Impostazioni dei singoli tipi di problemi |

### 8.2 Oggetto Task

| Campo | Tipo | Predefinito | Descrizione |
|-------|------|---------|-------------|
| problemType | Stringa | "" | Tipo di problema, vedere [Tipi di problemi](#10-tipi-di-problemi). Una stringa vuota è un gruppo di attività |
| children | Array | vuoto | Array di oggetti Task risolti uno dopo l'altro, usato solo da un gruppo |
| nIterations | Intero | 1 | Numero di ripetizioni del gruppo |
| cvgValue | Numero | 1e-5 | Valore di convergenza che termina in anticipo le ripetizioni, con 0 vengono eseguite tutte |

L'attività superiore è un gruppo, i tipi di problemi sono i suoi figli:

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

### 8.3 Oggetto Time Solver

| Campo | Tipo | Predefinito | Descrizione |
|-------|------|---------|-------------|
| enabled | Booleano | false | Risolvi un problema dipendente dal tempo |
| timeMarchApproximation | Intero | 0 | 0 - differenza centrale, 1 - differenza all'indietro, 2 - differenza in avanti |
| inputStartTime | Numero | 0 | Tempo iniziale in `s` |
| inputTimeStepSize | Numero | 0.001 | Dimensione del passo temporale in `s` |
| inputNTimeSteps | Intero | 1 | Numero di passi temporali |
| outputFrequency | Intero | 1 | I risultati vengono salvati ogni n passi temporali |
| times | Array\<Numero\> | un passo | Tempi di tutti i passi temporali in `s` |
| currentTimeStep | Intero | 0 | Indice del passo temporale corrente in `times` |
| computedTime | Numero | 0 | Ultimo tempo calcolato in `s` |

### 8.4 Oggetto Matrix Solver

| Campo | Tipo | Predefinito | Descrizione |
|-------|------|---------|-------------|
| type | Intero |  | 1 - gradiente coniugato (CG), 2 - residuo minimo generalizzato (GMRES) |
| nInnerIterations | Intero | 10 (CG), 200 (GMRES) | Numero di iterazioni interne |
| nOuterIterations | Intero | 1000 (CG), 10 (GMRES) | Numero di iterazioni esterne |
| solverCvgValue | Numero | 1e-10 | Valore di convergenza |
| outputFrequency | Intero | 100 | La convergenza viene scritta ogni n iterazioni |

Un oggetto senza un `type` valido viene ignorato. Un solutore non elencato mantiene la configurazione predefinita.

### 8.5 Oggetto Monitoring Point

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| variableType | Stringa | Sì | Variabile monitorata, vedere [Variabili](#11-variabili) |
| position | Vettore | Sì | Posizione in `m` |

### 8.6 Oggetto Setup

| Oggetto | Campo | Tipo | Predefinito | Descrizione |
|--------|-------|------|---------|-------------|
|  | restart | Booleano | false | Continua dai risultati salvati |
| radiationSetup | resolution | Intero | 200 | Risoluzione dei fattori di vista: 100 - bassa, 200 - media, 300 - alta |
| radiationSetup | viewFactorMatrixFile | Stringa | "" | File della matrice dei fattori di vista |
| modalSetup | method | Intero | 1 | 0 - modo dominante, 1 - più modi |
| modalSetup | nIterations | Intero | 100 | Numero di iterazioni |
| modalSetup | nModesToExtract | Intero | 10 | Numero di modi da estrarre |
| modalSetup | convergenceValue | Numero | 1e-9 | Valore di convergenza |
| modalSetup | mode | Intero | 0 | Indice del modo corrente |
| modalSetup | frequency | Numero | 0 | Frequenza del modo corrente in `Hz` |
| meshSetup | variables | Array\<Stringa\> | vuoto | Variabili in base alle quali viene raffinata la mesh |
| meshSetup | minEdgeLength | Numero | 0 | Lunghezza minima dello spigolo in `m` |
| meshSetup | maxEdgeLength | Numero | 0 | Lunghezza massima dello spigolo in `m` |
| acousticSetup | analysisType | Intero | 0 | 0 - transitoria, 1 - armonica |
| acousticSetup | frequencyStart | Numero | 20 | Prima frequenza in `Hz` |
| acousticSetup | frequencyStep | Numero | 20 | Incremento di frequenza in `Hz` |
| acousticSetup | nFrequencies | Intero | 1 | Numero di frequenze |
| acousticSetup | referencePressure | Numero | 2e-5 | Pressione di riferimento del livello di pressione sonora in `Pa` |
| acousticSetup | frequencyIndex | Intero | 0 | Indice della frequenza corrente |
| particleSetup | maximumSaturation | Numero | 0 | Concentrazione massima possibile in `kg/m^3`, 0 significa illimitata |
| particleSetup | diffusionCoefficient | Numero | 0 | Coefficiente di diffusione in `m^2/s` |
| stressSetup | transientType | Intero | 0 | 0 - dinamica, 1 - quasi statica |
| stressSetup | hhtAlpha | Numero | 0 | Coefficiente di Hilber-Hughes-Taylor da -1/3 a 0 |
| stressSetup | lumpedMass | Booleano | false | Usa la matrice di massa concentrata |
| fluidSetup | turbulenceModel | Intero | 0 | 0 - nessuno (laminare), 1 - zero equazioni, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Numero | 0.05 | Intensità di turbolenza all'ingresso da 0 a 1, usata da k-epsilon |
| fluidSetup | interfaceTracking | Booleano | false | Traccia l'interfaccia di due fluidi |

## 9. Risultati

Un modello non risolto non ha bisogno di questo oggetto.

### 9.1 Oggetto Results

| Campo | Tipo | Descrizione |
|-------|------|-------------|
| nNodes | Intero | Numero di nodi a cui appartengono i risultati |
| nElements | Intero | Numero di elementi a cui appartengono i risultati |
| variables | Array | Array di oggetti Variable |
| supportReactions | Array | Array di oggetti Support Reaction |
| appliedLoad | Vettore | Carico totale applicato in `N` |

Le dimensioni `nNodes` e `nElements` vengono riprese dalla mesh all'apertura del file. Una variabile il cui numero di valori non corrisponde alla mesh viene rimossa.

### 9.2 Oggetto Variable

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|----------|-------------|
| type | Stringa | Sì | Tipo di variabile, vedere [Variabili](#11-variabili) |
| applyType | Intero | Sì | A cosa appartengono i valori: 1 - nodi, 2 - elementi |
| name | Stringa | Sì | Nome della variabile |
| units | Stringa | Sì | Unità della variabile |
| vectors | Array | Sì | Un oggetto per uno scalare, tre (x, y, z) per un vettore |
| data | Oggetto | No | Impostazioni di visualizzazione della variabile |

Ogni oggetto in `vectors` ha i campi `name` (Stringa), `units` (Stringa) e `values` (Array\<Numero\>) con un valore per ogni nodo o elemento.

L'oggetto `data` ha i campi:

| Campo | Tipo | Descrizione |
|-------|------|-------------|
| minDisplayValue | Numero | Valore visualizzato più basso |
| maxDisplayValue | Numero | Valore visualizzato più alto |
| displayValueRange | Booleano | Mostra l'intervallo dei valori |
| valueRangeName | Stringa | Nome dell'intervallo dei valori |
| scale | Numero | Scala dei vettori o della deformazione |

### 9.3 Oggetto Support Reaction

| Campo | Tipo | Descrizione |
|-------|------|-------------|
| entityType | Intero | Genere dell'entità di vincolo: 1 - punto, 2 - linea, 4 - superficie, 8 - volume |
| name | Stringa | Nome dell'entità di vincolo |
| force | Vettore | Forza di reazione in `N` |

## 10. Tipi di problemi

| Tipo | Nome | Codice |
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

_Nota: Il problema d'onda generale (`prb-wave`) è riservato e non viene proposto dall'applicazione._

Il codice viene usato in `problemTypeMask`. Ad esempio, 96 (32 + 64) indica sia la trasmissione del calore nei fluidi sia la trasmissione del calore.

## 11. Variabili

| Tipo | Nome | Unità |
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

_Nota: Gli identificatori `var-acoustic_particle_velocitty` e `var-heat_transfer_coefficientt` fanno parte del formato del file, compresa la loro grafia._

## 12. Esempio

Di seguito è riportato un esempio di tetraedro in acciaio con una temperatura prescritta su una delle facce, preparato per un calcolo di trasmissione del calore:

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

## 13. Note di implementazione

**Coerenza:** Un file viene rifiutato se un elemento ha un tipo sconosciuto o un numero errato di nodi, oppure se `nodeIDs` o `elementIDs` contengono un indice inesistente. Gli indici non validi in `elementGroupIDs` vengono rimossi. Le entità possono contenere solo elementi del proprio genere.

**Compressione:** Un file con estensione `.json.gz` è lo stesso JSON compresso con gzip, di solito a circa un quarto della dimensione. Può essere decompresso con gli strumenti comuni. L'applicazione lo scrive quando *Disposizione del file JSON* nelle *Impostazioni dell'applicazione* è impostata su *Compressa*, oppure quando nella finestra di salvataggio è selezionato "File di modello JSON compressi".

**Record:** Ogni passo temporale, modo o frequenza di una soluzione dipendente dal tempo, modale o armonica viene salvato in un proprio file, ad es. `model-00000012.json`. Il file del modello `model.json` è un modello completo con i risultati dell'ultimo record salvato. Un modello senza una soluzione di questo tipo è un unico file.

**Tipi sconosciuti:** A parte i tipi di elementi, un identificatore di tipo sconosciuto non viene segnalato come errore. Viene sostituito dal tipo "none", ad es. `var-none`.

**Contenuto sconosciuto:** Le chiavi sconosciute vengono ignorate e vanno perse al salvataggio del modello.

**Ordine delle chiavi:** L'ordine delle chiavi non è significativo. La libreria scrive tutte le chiavi in ordine alfabetico.
