# Generatore di mesh Range - Manuale teorico e guida utente

Questo documento descrive il generatore di mesh tetraedriche di Range FEA,
`range-element-lib`: la geometria che accetta, gli algoritmi usati per riempirla
di elementi, il significato dei suoi controlli di qualità, l'interfaccia grafica
e un esempio di generazione svolto.

Il generatore **Range** è usato da **Genera mesh 3D** per produrre mesh di
volume tetraedriche.

Il generatore prepara la discretizzazione su cui viene risolto un problema
fisico. Non risolve alcuna equazione di campo, non assegna materiali e non
dimostra che una soluzione sia indipendente dalla sua mesh. I manuali dei
problemi corrispondenti, come [Flusso di fluidi](theory_fluid.md) e
[Trasmissione del calore](theory_heat.md), spiegano queste parti di un'analisi.

**Indice**

1. [Fondamenti teorici](#1-fondamenti-teorici)
2. [Interfaccia grafica](#2-interfaccia-grafica)
3. [Tutorial - mesh di un cubo unitario](#3-tutorial---mesh-di-un-cubo-unitario)
4. [Verificare una mesh](#4-verificare-una-mesh)
5. [Limitazioni e risoluzione dei
   problemi](#5-limitazioni-e-risoluzione-dei-problemi)
6. [Interfaccia della libreria](#6-interfaccia-della-libreria)

---

## 1. Fondamenti teorici

### 1.1 Dominio, geometria di ingresso e vincoli

Sia `Omega` la regione tridimensionale di cui creare la mesh. Il suo contorno è
dato da triangoli piani. Altri triangoli possono separare materiali o
sottodomini all'interno di `Omega`, e spigoli prescritti possono rappresentare
linee o dettagli geometrici che devono sopravvivere alla generazione.

Questa descrizione è un **complesso lineare a tratti**: la geometria è fatta di
punti, segmenti rettilinei e parti piane. Una superficie CAD curva è
rappresentata dai suoi triangoli di superficie; il generatore non dispone di una
superficie CAD sottostante su cui proiettare un nuovo nodo.

| Ingresso | Significato |
|---|---|
| Nodi | Coordinate, un marcatore di punto facoltativo e un valore positivo facoltativo di dimensione della mesh |
| Triangoli | Il contorno esterno e le interfacce interne, con marcatori di superficie |
| Spigoli | Segmenti prescritti, con marcatori di linea |
| Tetraedri esistenti | Volumi di origine e interfacce facoltativi per la ricostruzione |

I marcatori sono identificatori interi. Permettono all'applicazione di
ricollegare le entità generate ai gruppi di punti, linee, superfici e volumi. La
libreria in sé non interpreta un marcatore come materiale, condizione al
contorno o unità fisica.

Una superficie deve essere **chiusa e conforme**. I triangoli possono
incontrarsi in un vertice comune o lungo un intero spigolo comune. Un incrocio,
una fessura o un vertice che giace all'interno dello spigolo di un altro
triangolo senza una divisione corrispondente non formano un contorno conforme.
Anche i vincoli espliciti di linea su una superficie richiedono una connettività
compatibile. Si consiglia un'orientazione coerente della superficie.

Occorre distinguere tra i requisiti di ingresso della libreria e il flusso di
lavoro dell'applicazione. Nell'applicazione, **Verifica integrità della
superficie** può tentare di dividere gli elementi che si intersecano prima di
chiamare il generatore. Questa pre-elaborazione appartiene a `range-model-lib`;
non è eseguita da `RTetraMesher` stesso.

### 1.2 Tetraedri e misure geometriche

Un tetraedro lineare ha quattro posizioni di vertice `a`, `b`, `c` e `d`. Si
definiscono

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Il generatore ordina i vertici in uscita in modo che `D > 0`. Un determinante
nullo indica un tetraedro piatto; un determinante negativo indica che l'ordine
dei vertici è invertito. La diagnostica numerica rifiuta anche i volumi non
finiti.

Le sei lunghezze degli spigoli sono `l_ij = |x_j - x_i|`. Due misure di forma
usate dal generatore non devono essere confuse:

| Misura | Definizione | Tetraedro regolare |
|---|---|---|
| Rapporto raggio/spigolo `q_R` | Raggio della sfera circoscritta `R` diviso per lo spigolo più corto `l_min` | `sqrt(6)/4`, circa `0.6123724` |
| Rapporto d'aspetto `q_A` | Spigolo più lungo `l_max` diviso per l'altezza minore `h_min` | `sqrt(3/2)`, circa `1.224745` |
| Angolo diedro minimo | Minore angolo interno tra due facce del tetraedro | circa `70.52878 degrees` |

Il **rapporto raggio/spigolo** controlla il raffinamento. Il **rapporto
d'aspetto** è una statistica riportata. Un limite raggio/spigolo di `1.6` non
significa quindi un limite del rapporto d'aspetto di `1.6`.

Se `A_i` è l'area della faccia opposta al vertice `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Il centro della sfera circoscritta `o = a + r` si ricava da

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Per normali delle facce orientate in modo coerente `n_i` e `n_j`, l'angolo
diedro interno può essere valutato come

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

con conversione in gradi. Questa forma conserva gli angoli piccoli in modo più
affidabile della sottrazione di valori quasi uguali in un calcolo di arcocoseno.

Un **elemento a scheggia** (sliver) può avere spigoli di lunghezza comparabile e
tuttavia un volume quasi nullo. Le lunghezze degli spigoli o il solo rapporto
raggio/spigolo sono quindi verifiche di qualità insufficienti: esaminare anche
gli angoli diedri e il numero di elementi quasi piatti.

### 1.3 Tetraedrizzazione di Delaunay iniziale

`RDelaunayTetrahedralizer` parte dai punti di ingresso. Sceglie un tetraedro
iniziale non degenere e inserisce i punti restanti con una costruzione
incrementale di **Bowyer-Watson**:

1. Localizzare il nuovo punto nella tetraedrizzazione corrente.
2. Trovare la cavità connessa dei tetraedri le cui sfere circoscritte lo
   contengono.
3. Rimuovere tali tetraedri.
4. Unire il nuovo punto al contorno triangolare della cavità.
5. Aggiornare le informazioni sui vicini e sulla posizione dei vertici.

Una tetraedrizzazione di Delaunay soddisfa la condizione della sfera vuota: la
sfera circoscritta aperta di un tetraedro non contiene altri punti di ingresso.
È una disposizione iniziale utile, ma non riproduce ogni triangolo di superficie
prescritto né garantisce un buon angolo diedro minimo.

Prima dell'inserimento i punti vengono ordinati lungo una curva che riempie lo
spazio, in modo che posizioni successive tendano a essere vicine. Le coordinate
duplicate rilevate durante l'inserimento vengono associate a un vertice attivo
esistente. Non si tratta di una saldatura generale dei nodi vicini né di una
riparazione della superficie. I dati di uscita diretti possono conservare voci
di ingresso duplicate inutilizzate, perché le posizioni dei nodi di ingresso
nell'elenco dei nodi vengono mantenute.

L'esterno dell'inviluppo convesso è rappresentato da **tetraedri fantasma** con
un vertice all'infinito. Forniscono un esterno esplicito per la localizzazione
dei punti e la successiva classificazione delle regioni; non vengono mai
esportati come elementi finiti.

### 1.4 Predicati robusti e tolleranza geometrica

Due predicati guidano le decisioni topologiche:

| Predicato | Decisione |
|---|---|
| `orient3d(a,b,c,d)` | Da quale lato del piano passante per tre punti si trova il quarto punto |
| `inSphere(a,b,c,d,p)` | Se `p` è all'interno, all'esterno o sulla sfera circoscritta di un tetraedro orientato positivamente |

`RGeometricPredicates` valuta prima un'espressione in virgola mobile con un
limite di errore. Un segno incerto viene valutato di nuovo con espansioni in
virgola mobile. Le configurazioni esattamente cosferiche vengono risolte da una
perturbazione simbolica deterministica basata sull'ordine dei punti, e non
spostando fisicamente i nodi.

Questi predicati proteggono le decisioni sul segno. Coordinate, centri delle
sfere circoscritte, posizioni di levigatura e la maggior parte dei valori di
qualità restano quantità in virgola mobile. Predicati esatti non rendono esatta
tutta la geometria costruita né recuperabile ogni ingresso vincolato.

La **tolleranza di complanarità** adimensionale ha un ruolo distinto. Triangoli
di superficie vicini con lo stesso marcatore possono appartenere a una stessa
faccetta quando le loro normali soddisfano la verifica angolare

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

e i triangoli si trovano su lati opposti del loro spigolo comune. La mesh usa
anche tolleranze di orientazione scalate per evitare di creare celle
numericamente piatte vicino a un piano. L'opzione non è una distanza assoluta
per unire superfici vicine qualsiasi o per chiudere fori.

### 1.5 Recupero del contorno e faccette piane

Nella mesh di Delaunay iniziale possono mancare spigoli o triangoli prescritti.
Il recupero del contorno li rende parte della mesh tetraedrica.

Il contorno di lavoro contiene **sottosegmenti** e **sottofacce**. Un
sottosegmento è uno spigolo che non deve essere eliminato da uno scambio: una
linea esplicita, il bordo di un gruppo di superfici, uno spigolo vivo o un altro
spigolo che separa faccette. Una sottofaccia è un triangolo della triangolazione
corrente del contorno.

Triangoli complanari vicini con lo stesso marcatore, non separati da un
sottosegmento, formano una **faccetta**. Il profilo della faccetta è prescritto;
le sue diagonali interne possono cambiare. Di conseguenza, una superficie piana
può avere una disposizione di triangoli diversa dopo la generazione, anche se la
sua forma e il suo gruppo di superfici sono conservati.

I sottosegmenti mancanti vengono trattati prima delle sottofacce mancanti. Il
recupero può:

- adottare una diagonale compatibile o una triangolazione convalidata di una
  zona piana già presente nella mesh di volume;
- dividere un segmento vincolato;
- inserire un nodo su una faccetta e sostituirne la triangolazione di superficie
  locale;
- ritentare nel baricentro di un triangolo un posizionamento non riuscito nel
  centro della sfera circoscritta.

La sostituzione di una zona piana viene verificata prima di essere confermata,
compresi il contorno, gli spigoli vincolati, l'insieme dei vertici, l'area,
l'orientazione e il marcatore di superficie. Si evita così di imporre una scelta
particolare delle diagonali piane con suddivisioni ripetute.

Un punto inserito sostituisce una cavità di volume il cui contorno è visibile da
quel punto. Le sottofacce di contorno recuperate bloccano le cavità, a meno che
non vengano esse stesse esplicitamente sostituite. In questo modo il
raffinamento evita di attraversare una parete o un'interfaccia tra materiali già
recuperata.

Il recupero ha salvaguardie di lunghezza e di lavoro. La scala minima di
divisione attuale si basa sulla diagonale del parallelepipedo di ingombro del
modello `L_model`:

```
l_split = 1e-8 * L_model
```

Un dettaglio vincolato può raggiungere questo limite per divisioni ripetute
anche quando la superficie originale ha triangoli molto più grandi. Un errore a
quella scala è un errore del recupero, non la prova che i triangoli di ingresso
si intersecano.

### 1.6 Rimozione dell'esterno e classificazione delle regioni

Dopo il recupero, i triangoli fungono da barriere nel grafo di adiacenza dei
tetraedri. La classificazione si propaga prima dai tetraedri fantasma senza
attraversare tali barriere. Tutte le celle finite così raggiunte sono fuori dal
dominio e vengono escluse dalla mesh esportata.

Ogni insieme connesso restante di tetraedri diventa una **regione**. Ciò
consente solidi separati e interfacce interne conformi tra materiali.

Un guscio interno chiuso non è automaticamente una cavità vuota. Separa un'altra
regione limitata, anch'essa discretizzata. Un foro passante collegato
all'esterno è diverso: il suo spazio vuoto è raggiungibile dall'esterno.
`RTetraMeshData` non ha un ingresso esplicito di semi di foro per rimuovere una
regione chiusa qualsiasi. Verificare le regioni conservate quando si modellano
gusci annidati.

### 1.7 Raffinamento: dimensione, forma e invasione

Con **Mesh di qualità** attivo, `RTetraMeshRefiner` inserisce le celle non
accettabili in una coda di priorità. Le violazioni di dimensione vengono
trattate prima di quelle di forma.

Un tetraedro può essere contrassegnato per il raffinamento quando non rispetta
uno qualsiasi dei criteri attivi:

```
V > V_max                          criterio di volume massimo
R / l_min > q_max                  criterio raggio/spigolo
theta_min,free < theta_requested    criterio dell'angolo diedro
R > 0.75 * h                       criterio della funzione di dimensione della mesh
```

`h` è la media dei valori positivi di dimensione della mesh nei nodi di vertice
della cella. Le dimensioni dei nuovi nodi vengono interpolate dalle informazioni
di mesh esistenti. Quando sono attivi sia il volume massimo sia una funzione di
dimensione, entrambi possono contrassegnare una cella come troppo grande.

La funzione di dimensione è una scala locale desiderata, non la promessa che
ogni spigolo sia compreso tra le lunghezze minima e massima dello spigolo
inserite nell'interfaccia. La verifica effettiva della cella usa il raggio della
sfera circoscritta. Come riferimento, un tetraedro regolare con spigolo di
lunghezza `a` ha

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Il raffinamento propone il centro della sfera circoscritta. Se raggiungerlo o
inserirlo invadesse uno spigolo o una faccia vincolata, si considera invece la
divisione di quell'elemento del contorno. Gli inserimenti sono soggetti anche a
verifiche di distanza minima e di protezione dei dettagli. Agli inserimenti
accettati segue una riparazione locale, e le celle scadenti appena create
tornano nella coda.

Una coppia di facce prescritte fissa l'angolo diedro tra di esse. Nel verificare
l'angolo diedro minimo richiesto, il generatore separa questi angoli **vincolati
dalla geometria** da quelli liberi. La suddivisione non può eliminare un angolo
imposto dalla superficie di ingresso senza cambiare quella superficie.

Il raffinamento è limitato da passaggi, limiti di tentativi, lunghezze minime,
salvaguardie di distanza e budget di nodi. Può restituire una mesh valida che
ancora non raggiunge gli obiettivi di qualità o dimensione. Sono l'avviso e i
conteggi finali, e non la sola conclusione corretta, a dire se tali obiettivi
sono stati raggiunti.

### 1.8 Ottimizzazione locale limitata

`RTetraMeshOptimizer` esegue una riparazione iniziale dopo la classificazione.
Con la mesh di qualità attiva esegue anche un'ottimizzazione finale dopo il
raffinamento. Le riparazioni sono operazioni locali, tra cui scambi di facce e
spigoli, riposizionamento di vertici interni aggiunti idonei e tentativi
limitati di sostituzione di zone o di posizionamento di punti per le celle
difficili.

L'ottimizzatore verifica nelle sostituzioni proposte il volume positivo, la
connettività, la coerenza delle regioni, le facce e gli spigoli prescritti e
l'accettabilità della qualità. I vertici del contorno non vengono levigati fuori
dalla loro superficie. I vertici di ingresso originali non sono idonei alle
operazioni di riposizionamento dei vertici interni aggiunti.

La valutazione della qualità comprende il rapporto medio

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 sui sei spigoli )
```

che vale `1` per un tetraedro regolare e tende a `0` quando la cella si
appiattisce. È considerato insieme alle misure raggio/spigolo e degli angoli
diedri, con regole di accettazione specifiche per ogni fase.

Non si afferma di raggiungere un ottimo globale né di terminare con una qualità
perfetta. Le passate ordinate, le visite alle zone e i tentativi di
posizionamento hanno budget finiti. Un messaggio su un budget di coda raggiunto
descrive un limite di lavoro; non equivale a un elemento non valido né a un
recupero del contorno non riuscito.

### 1.9 Uscita lineare e quadratica

La mesh geometrica è generata con tetraedri a quattro nodi. Per l'uscita
**Quadratico (secondo ordine)** viene poi aggiunto un nodo nel punto medio di
ogni spigolo unico, condiviso dagli elementi incidenti in quello spigolo:

| Entità | Lineare | Quadratica |
|---|---|---|
| Spigolo | 2 nodi di vertice | 2 nodi di vertice e 1 nodo di metà spigolo |
| Triangolo | 3 nodi di vertice | 3 nodi di vertice e 3 nodi di metà spigolo |
| Tetraedro | 4 nodi di vertice | 4 nodi di vertice e 6 nodi di metà spigolo |

Per le coordinate baricentriche del tetraedro da `L_0` a `L_3`, le funzioni di
forma quadratiche standard associate a tali nodi sono

```
N_i  = L_i * (2 * L_i - 1)     vertice i
N_ij = 4 * L_i * L_j           spigolo i-j
```

I nodi di metà spigolo restano su spigoli rettilinei. Scegliere il secondo
ordine non proietta un contorno sfaccettato su una superficie CAD curva, non
migliora la forma delle celle lineari sottostanti e non esegue un altro
passaggio di raffinamento. Le statistiche di qualità usano la geometria dei nodi
di vertice; i nodi di metà spigolo aggiunti sono contati separatamente.

L'uscita quadratica non implica nemmeno che ogni solutore fisico supporti questi
tipi di elemento. Consultare il manuale del problema pertinente prima di
scegliere l'ordine per un'analisi.

### 1.10 Ricostruzione e trasferimento dei risultati

**Ricostruisci mesh (riusa i nodi attuali)** fornisce i tetraedri esistenti come
informazione aggiuntiva sulle regioni e sulle loro interfacce. Le facce che
separano marcatori di volumi di origine diversi vengono recuperate anche se il
modello non ha lì triangoli di superficie espliciti.

La ricostruzione parte comunque da una nuova tetraedrizzazione dei nodi di
vertice di ingresso. Non conserva ogni vecchio elemento, ogni vecchia faccia né
i vecchi numeri degli elementi. Le regioni in uscita vengono associate ai
marcatori dei volumi di origine campionando i tetraedri di origine. Dopo una
rigenerazione complessa controllare l'assegnazione di regioni e materiali.

A livello di applicazione, un ingresso del secondo ordine viene ridotto alla
geometria dei nodi di vertice prima della generazione. Se è richiesta un'uscita
del secondo ordine vengono creati nuovi nodi di metà spigolo. Chi chiama
direttamente la libreria deve gestire da sé la corrispondente conversione
dell'ingresso.

**Mantieni i risultati calcolati** è gestito da `RMeshResultsInterpolator` in
`range-model-lib`. Le variabili nodali vengono trasferite mediante
interpolazione sugli elementi; le variabili di elemento prendono i valori dagli
elementi di origine localizzati del tipo appropriato. Quando la nuova posizione
è fuori dalla vecchia mesh si possono usare le informazioni dell'elemento più
vicino.

Questo trasferimento non è una nuova soluzione né una proiezione conservativa di
massa, energia o forze. Verificare i bilanci e risolvere di nuovo prima di
accettare i risultati sulla nuova mesh.

---

## 2. Interfaccia grafica

Aprire `Geometria` -> `Volume` -> `Genera mesh tetraedrica` per visualizzare
**Genera mesh 3D**. La descrizione più breve dell'azione si trova in [Genera
mesh
tetraedrica](../../actions/it/action_geometry-volume_generate_tetrahedra.md).

Per generare la geometria non servono né un materiale né un tipo di problema.
Servono in seguito, per l'analisi che la utilizza.

### 2.1 Ordine e verifiche della geometria

| Controllo | Significato per il generatore Range |
|---|---|
| Ordine degli elementi | Uscita lineare o quadratica; è preselezionato l'ordine di una mesh di volume esistente |
| Verifica integrità della superficie | Tenta di dividere le intersezioni prima della generazione; attivo per impostazione predefinita in un modello senza volumi |
| Ricostruisci mesh (riusa i nodi attuali) | Usa le regioni tetraedriche e le interfacce esistenti; disponibile quando esistono già volumi |
| Mantieni i risultati calcolati | Interpola le variabili esistenti sulla nuova mesh; disponibile quando esistono variabili |

L'applicazione genera la mesh su una copia di lavoro. Il modello generato viene
rimesso nella sessione dopo una generazione e un consolidamento riusciti. La
versione del modello precedente alla generazione viene salvata dall'attività di
generazione dell'applicazione.

L'elaborazione dell'integrità della superficie non sostituisce l'ispezione della
geometria. Una superficie priva di intersezioni può ancora avere una fessura, un
nodo sospeso, interfacce incompatibili o dettagli che il recupero non riesce a
risolvere.

### 2.2 Controlli di qualità

| Controllo | Significato |
|---|---|
| Mesh di qualità | Attiva il raffinamento di dimensione/qualità e l'ottimizzazione finale; il recupero del contorno e la riparazione iniziale avvengono anche quando è disattivato |
| Volume massimo dell'elemento | Volume superiore richiesto, positivo; `0` disattiva questo singolo criterio |
| Genera funzione di dimensione della mesh | Costruisce una scala desiderata variabile nello spazio da una variabile di risultato esistente |
| Variabile sorgente | Il risultato il cui gradiente spaziale guida il campo di dimensione, comprese le variazioni di direzione dei risultati vettoriali |
| Lunghezza minima del bordo | Valore inferiore desiderato del campo di dimensione, assegnato ai punti con forte variazione |
| Lunghezza massima del bordo | Valore superiore desiderato del campo di dimensione, assegnato ai punti con bassa variazione |

I controlli del campo di dimensione richiedono una variabile esistente e vengono
usati solo quando **Mesh di qualità** e **Genera funzione di dimensione della
mesh** sono entrambi attivi. La funzione di dimensione non viene generata
semplicemente riaprendo la finestra di dialogo: è un'opzione esplicita.
Scegliere lunghezze positive con il minimo non superiore al massimo. Il campo di
dimensione segue la **variazione per unità di distanza**, e non il valore o il
modulo del risultato selezionato. Per ogni elemento l'indicatore è la massima
variazione direzionale tra coppie di nodi

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

dove per i risultati vettoriali il numeratore è la norma euclidea delle
differenze delle componenti. Un campo di velocità che cambia direzione può
quindi richiedere raffinamento anche a velocità costante in modulo. I risultati
di elemento vengono prima interpolati sui nodi. Ogni nodo riceve l'indicatore
maggiore dei suoi elementi incidenti.

I gradienti nulli e quelli non superiori a `0.001` volte il gradiente più forte
usano **Lunghezza massima del bordo**. Le differenze dell'ordine
dell'arrotondamento in virgola mobile vengono ignorate. Gradienti più forti
riducono la dimensione richiesta verso **Lunghezza minima del bordo**; la
finestra di dialogo satura a metà del gradiente più forte. Il confronto è
relativo all'interno del campo selezionato, non una soglia assoluta in unità di
temperatura, pressione o di un'altra variabile. Un gradiente uniforme non nullo
richiede una dimensione uniforme. Un campo costante richiede ovunque la
dimensione maggiore.

Il campo di dimensione non rimuove i nodi esistenti e non disattiva gli altri
criteri di raffinamento. Per evitare che un piccolo limite globale di volume
imponga un raffinamento nelle regioni piatte, impostare **Volume massimo
dell'elemento** a `0` o scegliere un limite adeguatamente ampio, e impostare
**Lunghezza massima del bordo** alla scala grossolana desiderata. I vincoli di
qualità degli elementi e il recupero del contorno possono comunque richiedere un
raffinamento locale.

I valori predefiniti attuali dell'applicazione comprendono un limite
raggio/spigolo di `1.6`, un volume massimo di `0.1 m^3`, elementi lineari e mesh
di qualità attiva. L'applicazione passa al generatore Range un obiettivo di
angolo diedro minimo di **10 gradi**. Il rapporto raggio/spigolo, l'obiettivo di
angolo diedro, la tolleranza e il budget di nodi della libreria non hanno
controlli separati in questa finestra. La sezione 6 distingue i valori
predefiniti diretti della libreria dalle impostazioni dell'applicazione.

### 2.3 Unità e scala del modello

L'applicazione indica il volume in `m^3` e le lunghezze del campo di dimensione
in `m`. Assicurarsi che le coordinate importate usino la scala prevista prima di
impostare l'uno o l'altro valore. Un modello importato mille volte troppo grande
ha volumi un miliardo di volte troppo grandi.

La sola libreria non assegna alcun sistema di unità. Se le sue coordinate usano
un'unità di lunghezza `U`, le dimensioni della mesh usano `U` e i limiti di
volume `U^3`. Gli angoli sono in gradi e i rapporti di forma sono adimensionali.

Per un raffinamento tridimensionale approssimativamente uniforme, dimezzare la
scala di lunghezza può richiedere circa otto volte più celle. I dettagli del
contorno, le riparazioni di qualità e i vincoli possono modificare sensibilmente
questa stima.

---

## 3. Tutorial - mesh di un cubo unitario

Questo esempio separa le verifiche della mesh da qualsiasi soluzione fisica.
Usare un cubo di sola superficie esteso da `(0,0,0)` a `(1,1,1)` in metri, con
sei facce chiuse. Una versione triangolata ha otto vertici e dodici triangoli.
La sezione 6.2 fornisce un esempio completo della libreria per esattamente
questa geometria.

Le verifiche analitiche sono

```
Volume del dominio = 1 m^3
Area esterna       = 6 m^2
```

### Passo 1 - ispezionare la superficie

Creare o importare il cubo chiuso, confermarne le dimensioni e cercare spigoli
aperti, facce duplicate e connettività incoerente. Una superficie che appare
soltanto chiusa nella vista può contenere comunque nodi distinti nella stessa
posizione apparente.

Salvare il modello prima di modificarne la mesh. Mantenere i gruppi di superfici
se facce diverse riceveranno in seguito condizioni al contorno diverse.

### Passo 2 - scegliere il generatore e una dimensione moderata

Aprire **Genera mesh 3D** e impostare:

| Impostazione | Valore |
|---|---|
| Generatore di mesh | Range |
| Ordine degli elementi | Lineare (primo ordine) |
| Verifica integrità della superficie | Attivo |
| Ricostruisci mesh (riusa i nodi attuali) | Disattivato per questo modello di sola superficie |
| Mantieni i risultati calcolati | Disattivato; l'esempio non ha variabili di soluzione |
| Mesh di qualità | Attivo |
| Volume massimo dell'elemento | `0.01 m^3` |
| Genera funzione di dimensione della mesh | Disattivato |

Fare clic su **OK**. Il generatore recupera la superficie, classifica la regione
racchiusa, raffina le celle e ottimizza la mesh.

### Passo 3 - leggere il risultato prima di risolvere

Verificare che sia stato creato un solo volume e che non siano stati segnalati
elementi non validi. La somma dei volumi dei tetraedri deve essere `1 m^3` e
l'area esterna deve restare `6 m^2`, entro la precisione numerica.

Se ogni elemento soddisfa `V <= 0.01 m^3`, servono almeno 100 tetraedri per
riempire questo cubo. È un limite inferiore, non una previsione del numero
esatto di celle: i criteri di forma possono richiedere più celle, e un avviso
può indicare un obiettivo di dimensione non raggiunto.

Esaminare gli intervalli di qualità, gli istogrammi e i contatori degli avvisi.
Il messaggio che la generazione è terminata correttamente non sostituisce la
verifica di questi valori.

### Passo 4 - raffinare e confrontare

Ripetere con `Volume massimo dell'elemento = 0.00125 m^3`, conservando una copia
della prima mesh. In questo modo l'obiettivo di volume è diviso per otto e la
scala di lunghezza del tetraedro regolare è all'incirca dimezzata.

Entrambe le mesh devono rappresentare lo stesso cubo e mantenere i suoi gruppi
di superfici. I numeri di nodi, i numeri di elementi e le diagonali interne non
devono stare in un rapporto fisso. Quando è assegnato un problema fisico,
confrontare sulle due mesh anche un risultato appropriato; la sola validità
geometrica non dimostra la convergenza della soluzione.

### Passo 5 - confrontare l'uscita quadratica

Generare di nuovo la prima mesh con **Quadratico (secondo ordine)** selezionato.
A parità di altre impostazioni di generazione, la conversione finale aggiunge
alla topologia lineare nodi di metà spigolo condivisi. Non migliora le misure di
qualità dei nodi di vertice. Esaminare il conteggio separato dei nodi di metà
spigolo e verificare che il solutore fisico scelto accetti elementi quadratici
prima di avviarlo.

---

## 4. Verificare una mesh

### 4.1 Geometria, topologia e gruppi

Verificare quanto segue prima di affidarsi a una mesh generata:

- Le regioni attese esistono; nessuna regione racchiusa è stata scambiata per un
  vuoto.
- Le interfacce interne separano i gruppi di volumi previsti.
- L'area della superficie esterna e il volume totale racchiuso concordano con il
  modello previsto.
- I marcatori di superficie, linea e punto corrispondono ancora ai gruppi e alle
  condizioni previsti nell'applicazione.
- Il numero di elementi non validi è zero e ogni tetraedro esportato ha un
  volume con segno positivo.

In una mesh chiusa, una faccia triangolare esterna appartiene a un solo
tetraedro. Una normale faccia interna appartiene a due tetraedri. Con `T`
tetraedri e `F_ext` facce esterne, il numero di facce triangolari uniche
soddisfa

```
F = (4 * T + F_ext) / 2
```

per una mesh tetraedrica conforme di tipo varietà (manifold). Anche i triangoli
delle interfacce interne tra materiali sono condivisi da due tetraedri; non sono
facce esterne.

### 4.2 Statistiche e popolazioni degli istogrammi

La generazione dettagliata stampa tabelle allineate in stile Range con i
conteggi di ingresso e uscita, i minimi/massimi di qualità e gli istogrammi.

| Tabella o campo | Interpretazione |
|---|---|
| Nodi di ingresso e triangoli di superficie | I dati forniti al generatore, prima dell'aggiunta di nodi |
| Spigoli vincolati di ingresso | Segmenti espliciti e derivati dalla geometria dopo l'inizializzazione del contorno; non solo gli elementi linea disegnati in origine |
| Semi di foro | Zero, perché il tipo di ingresso non ha un elenco esplicito di semi di foro |
| Nodi generati | Nodi di vertice e, per l'uscita quadratica, i nodi di metà spigolo aggiuntivi |
| Facce del contorno esterno | Facce incidenti in un solo tetraedro esportato |
| Facce sulle faccette di ingresso | Triangoli di contorno e di interfaccia recuperati |
| Nodi aggiunti su faccette/segmenti/interno | Dove sono stati inseriti nodi di Steiner |
| Nodi di metà spigolo | Nodi aggiunti dalla conversione quadratica finale, separati dal raffinamento |
| Angoli di ingresso minimi | Angoli nei triangoli di ingresso originali e tra faccette di ingresso incidenti, non angoli delle celle in uscita |

L'istogramma del rapporto d'aspetto ha **un campione per tetraedro valido**. Gli
istogrammi degli angoli delle facce hanno **dodici campioni per tetraedro
valido**, tre per ciascuna delle sue quattro facce. Gli istogrammi degli angoli
diedri hanno **sei campioni per tetraedro valido**. Una faccia interna
contribuisce tramite entrambe le celle incidenti; l'istogramma degli angoli
delle facce non è un istogramma dei triangoli di contorno unici.

Le classi degli istogrammi sono:

- Rapporto d'aspetto: soglie `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, poi la
  classe superiore illimitata. Una soglia esatta è inclusa nella classe
  inferiore.
- Angoli delle facce: classi di dieci gradi da `0` a `180 degrees`.
- Angoli diedri: `0-5`, `5-10`, classi di dieci gradi fino a `70-80`, `80-110`,
  classi di dieci gradi fino a `160-170`, poi `170-175` e `175-180 degrees`.

Le celle non valide sono contate separatamente ed escluse dal calcolo degli
intervalli e degli istogrammi. Un conteggio basso nell'istogramma non deve
nascondere un numero non nullo di elementi non validi.

### 4.3 Avvisi di qualità

Il riepilogo finale dei vincoli è più specifico di un singolo angolo minimo:

| Contatore | Significato |
|---|---|
| Raggio/spigolo | Celle che superano l'obiettivo raggio/spigolo attivo |
| Diedro | Celle con un angolo sotto l'obiettivo che non si trova tra due facce prescritte |
| Volume/dimensione | Celle che non rispettano il criterio attivo di volume o di raggio circoscritto/funzione di dimensione |
| Quasi piatte | Celle con `6*V/l_max^3 < 1e-12` |
| Non valide | Celle con connettività non valida, volume non positivo o volume non finito |
| Angoli vincolati dalla geometria | Celle con un angolo sotto l'obiettivo tra facce prescritte |

Il valore `p95` raggio/spigolo è il 95° percentile empirico dei valori
raggio/spigolo delle celle. Non è un percentile del rapporto d'aspetto.
Esaminare sia la distribuzione sia le sue celle peggiori; un buon percentile può
coesistere con alcuni elementi molto scadenti.

Il resoconto degli angoli inferiori a un grado distingue le coppie di facce
interne/libere e le coppie di facce prescritte. Una cella può comparire in
entrambe le categorie, quindi questi conteggi non vanno semplicemente sommati
come insiemi disgiunti.

L'**avviso sugli elementi a scheggia** dell'applicazione è un'altra verifica,
separata, basata sui rapporti tra le distanze dei nodi. Può segnalare elementi
sia di superficie sia di volume. Non è identica alla verifica dell'angolo diedro
minimo o degli elementi quasi piatti del generatore.

### 4.4 Avanzamento, profilazione ed esportazione diagnostica

Le etichette di avanzamento distinguono preparazione, recupero del contorno,
raffinamento, riparazione, ottimizzazione, conversione quadratica e diagnostica.
Le percentuali descrivono l'elenco di lavoro misurato in quel momento, non una
percentuale del tempo totale né una stima del tempo rimanente. Il lavoro
adattivo può crescere quando una divisione crea altre celle.

Il log riporta anche i tempi delle fasi e contatori di lavoro quali valutazioni
di qualità, riscontri nella cache, ricerche attorno ai vertici, visite alle zone
e budget raggiunti. Aiutano a capire se un'esecuzione lunga impiega il tempo a
recuperare la geometria, ad aggiungere nodi o a tentare riparazioni locali di
qualità.

Chi chiama direttamente la libreria può impostare `qualityReportPath` per
richiedere un resoconto diagnostico JSON. Comprende il riepilogo della qualità e
fino a 50 delle celle peggiori, le loro vicine, i vincoli e informazioni sui
tentativi di riparazione. Questa opzione non ha un controllo separato nella
finestra **Genera mesh 3D**.

### 4.5 Convergenza della mesh di un risultato fisico

Una mesh geometricamente valida è necessaria, ma non garantisce una soluzione
accurata agli elementi finiti. Ripetere l'analisi su una mesh più fine e
confrontare la grandezza che conta: uno spostamento, un flusso di calore, una
caduta di pressione, una forza di reazione o un'altra grandezza rilevante.

Una funzione di dimensione guidata da un risultato usa le differenze di una
variabile esistente per richiedere più dettaglio. Non è uno stimatore d'errore
certificato. Reinterpolare vecchi risultati su una mesh più fine senza risolvere
di nuovo non costituisce uno studio di convergenza.

---

## 5. Limitazioni e risoluzione dei problemi

### 5.1 Limitazioni geometriche e numeriche

- **Solo geometria piana a tratti.** Il raffinamento della superficie segue la
  triangolazione fornita. La curvatura CAD non viene recuperata da un file STL
  né dall'inserimento di punti medi.
- **È richiesto un ingresso conforme.** La libreria non esegue riparazioni CAD
  arbitrarie, unioni booleane, chiusura di fessure o riparazione di
  intersezioni. La pre-elaborazione dell'applicazione è un tentativo separato e
  limitato di migliorare l'ingresso.
- **Nessun seme di foro esplicito.** Ogni regione limitata che resta dopo la
  classificazione dell'esterno viene discretizzata. I gusci annidati non
  richiedono di per sé una cavità chiusa vuota.
- **Nessuna garanzia universale di qualità.** Angoli acuti, dettagli stretti e
  vincoli protetti possono impedire di raggiungere gli obiettivi richiesti di
  raggio/spigolo, angolo o dimensione.
- **Lavoro limitato.** I limiti di nodi, passaggi, distanza e zone impediscono
  una riparazione senza fine; possono lasciare violazioni di qualità o terminare
  il recupero del contorno con un errore.
- **Mesh di volume tetraedriche.** Il generatore non crea griglie esaedriche,
  strati limite prismatici, mesh di Delaunay pesate né una mesh con campo di
  dimensione anisotropo direzionale.
- **La ricostruzione cambia la connettività.** Conserva la geometria dei nodi di
  vertice di ingresso e usa le vecchie regioni, ma non promette di mantenere i
  vecchi numeri degli elementi né ogni vecchia diagonale.
- **Il trasferimento dei risultati richiede una verifica.** L'interpolazione non
  è una rimappatura conservativa né una soluzione di equilibrio.

### 5.2 Interpretare gli esiti comuni

| Esito | Verifica o azione successiva |
|---|---|
| I triangoli non racchiudono alcun volume | Esaminare fessure, giunzioni scollegate e facce mancanti; un guscio visivamente chiuso può essere topologicamente aperto |
| Uno spigolo o un triangolo del contorno non può essere diviso | Leggere il motivo del rifiuto indicato, gli identificatori dei nodi, le coordinate precise e la scala minima di divisione; esaminare il dettaglio locale prima di cambiare le tolleranze |
| Nessuna intersezione tra triangoli trovata, ma il recupero non riesce | Verificare la conformità, la scala dei dettagli e i limiti numerici del recupero; la verifica delle intersezioni non è un test completo della possibilità di generare la mesh |
| Le salvaguardie del raffinamento hanno rifiutato inserimenti | Esaminare i dettagli stretti e gli angoli vincolati; forzare altri inserimenti non è automaticamente un rimedio valido |
| Budget di coda o di nodi raggiunto | Esaminare quali obiettivi restano non raggiunti e se è giustificato altro lavoro o una modifica della geometria |
| Regione aggiuntiva inattesa dentro un guscio | Verificare la distinzione tra una regione di materiale racchiusa e un vuoto desiderato |
| Più nodi dopo aver cambiato solo l'ordine degli elementi | Verificare il numero di nodi di metà spigolo; la conversione quadratica aggiunge nodi di interpolazione senza un altro passaggio di raffinamento lineare |
| I risultati sulla nuova mesh cambiano dopo una nuova soluzione | Confrontare separatamente l'errore di interpolazione, l'errore di discretizzazione e la convergenza della soluzione fisica |

Non aumentare alla cieca la tolleranza di complanarità per far passare un caso
che fallisce. Essa cambia le classificazioni geometriche e può cancellare
distinzioni di cui il modello ha bisogno. Allo stesso modo, ridurre soltanto la
scala minima di divisione può prolungare suddivisioni ripetute senza recuperare
il vincolo mancante.

---

## 6. Interfaccia della libreria

### 6.1 Classi, valori predefiniti e ambito delle opzioni

`range-element-lib` dipende da `range-base-lib` e Qt e opera su semplici dati di
mesh. Non dipende da `RModel` né dalla sessione dell'applicazione. La
conversione da e verso un modello dell'applicazione appartiene a
`RModelTetraMesh` in `range-model-lib`.

| Classe | Responsabilità |
|---|---|
| `RTetraMesher` | Processo di generazione completo |
| `RTetraMeshData` | Nodi, spigoli, triangoli, tetraedri, marcatori e vicini |
| `RTetraMeshOptions` | Controlli di generazione, raffinamento e resoconto |
| `RGeometricPredicates` | Segni robusti di orientazione e di posizione rispetto alla sfera |
| `RDelaunayTetrahedralizer` | Tetraedrizzazione iniziale dei punti |
| `RTetraMesh` | Localizzazione dei punti, cavità, connettività e sostituzioni locali |
| `RBoundaryRecovery` | Segmenti/faccette prescritti e classificazione delle regioni |
| `RTetraMeshRefiner` | Raffinamento di dimensione/forma e salvaguardie di inserimento |
| `RTetraMeshOptimizer` | Riparazione limitata e miglioramento della qualità |
| `RTetraMeshQuality` | Valutazione della qualità e diagnostica dei vincoli |
| `RTetraMeshStatistics` | Conteggi, intervalli e istogrammi per il resoconto dettagliato |

Questi sono i **valori predefiniti diretti della libreria**, non una copia di
ogni impostazione dell'applicazione:

| Metodo di `RTetraMeshOptions` | Valore predefinito | Significato |
|---|---|---|
| `setVerbose(bool)` | `false` | Statistiche dettagliate e output di profilazione |
| `setReconstruct(bool)` | `false` | Usare i tetraedri di origine per regioni/interfacce |
| `setQualityMesh(bool)` | `true` | Raffinamento e ottimizzazione finale |
| `setRadiusEdgeRatio(double)` | `2.0` | `R/l_min` massimo richiesto; un valore non positivo disattiva questa verifica di raffinamento |
| `setMinDihedralAngle(double)` | `0 degrees` | Obiettivo esplicito di angolo minimo per il raffinamento; i valori positivi lo attivano |
| `setVolumeConstraint(double)` | `0` | Obiettivo di volume massimo; i valori positivi lo attivano |
| `setUseSizeFunction(bool)` | `false` | Usare le dimensioni positive fornite nei nodi di ingresso |
| `setTolerance(double)` | `1e-8` | Tolleranza relativa di complanarità |
| `setMaxSteinerNodes(unsigned int)` | `0` | Usare il budget interno predefinito, attualmente 5.000.000 di nodi aggiunti |
| `setElementOrder(int)` | `1` | Uscita lineare; `2` richiede la conversione con nodi di metà spigolo |
| `setQualityReportPath(string)` | vuoto | File diagnostico JSON facoltativo |

I limiti di nodi controllano il lavoro, non il numero finale esatto di nodi. Una
divisione del contorno può richiedere più di un inserimento prima che un limite
di raffinamento venga verificato di nuovo; anche il recupero e l'ottimizzazione
hanno proprie regole di lavoro limitato. I nodi quadratici di metà spigolo
vengono aggiunti in seguito e non fanno parte del budget di raffinamento di
Steiner. Il recupero iniziale del contorno ha una propria salvaguardia,
attualmente il minore tra il budget di nodi e `100*N_input + 100000` nodi
aggiunti.

### 6.2 Esempio - generare e verificare il cubo unitario

L'esempio C++ seguente usa le stesse impostazioni della prima mesh del tutorial.
Gli header e le dipendenze di collegamento sono forniti dal target CMake
`range-element-lib`. Un'applicazione più grande dovrebbe gestire anche `RError`
quando la generazione non riesce.

```cpp
#include <cmath>
#include <iostream>
#include <rel_tetra_mesher.h>

int main()
{
    RTetraMeshData input, output;
    const double nodes[8][3] = {
        {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
        {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
    };
    const int triangles[12][3] = {
        {0,2,1}, {0,3,2}, {4,5,6}, {4,6,7},
        {0,1,5}, {0,5,4}, {1,2,6}, {1,6,5},
        {2,3,7}, {2,7,6}, {3,0,4}, {3,4,7}
    };
    for (const auto &node : nodes)
    {
        input.addNode(node[0], node[1], node[2]);
    }
    for (const auto &triangle : triangles)
    {
        input.addTriangle(triangle[0], triangle[1], triangle[2], 0);
    }

    RTetraMeshOptions options;
    options.setVerbose(true);
    options.setQualityMesh(true);
    options.setRadiusEdgeRatio(1.6);
    options.setMinDihedralAngle(10.0);
    options.setVolumeConstraint(0.01);
    options.setTolerance(1e-10);
    options.setElementOrder(1);
    RTetraMesher::generate(input, options, output);

    double totalVolume = 0.0;
    for (size_t i = 0; i < output.getTetrahedra().size(); i++)
    {
        const double volume = output.findTetrahedronVolume(int(i));
        if (!(volume > 0.0) || !std::isfinite(volume))
        {
            return 1;
        }
        totalVolume += volume;
    }
    std::cout << "Tetrahedra: " << output.getTetrahedra().size()
              << ", total volume: " << totalVolume << '\n';
    return std::fabs(totalVolume - 1.0) < 1e-10 ? 0 : 1;
}
```

I tetraedri esportati portano marcatori di regione e indici dei vicini. Un
vicino mancante è `RTetraMeshData::noTetrahedron`. Esaminare i marcatori di
regione generati invece di affidarsi a un ordine particolare delle celle o a un
numero esatto di tetraedri.

Per i dati quadratici, la connettività dei vertici resta in `nodeIDs`; gli
indici aggiuntivi sono in `midNodeIDs`, o in `midNodeID` per uno spigolo.
L'ordine degli spigoli del tetraedro è `0-1, 1-2, 2-0, 0-3, 1-3, 2-3`; quello
del triangolo è `0-1, 1-2, 2-0`. I nodi di metà spigolo seguono i nodi di
ingresso e di Steiner nell'elenco dei nodi in uscita.

Chi ricostruisce dati quadratici chiamando direttamente la libreria deve prima
fornire una descrizione lineare adeguata con i nodi di vertice. L'involucro
dell'applicazione esegue questa conversione; passare ogni nodo medio come nuovo
vertice indipendente costituisce un ingresso di generazione diverso.
