# Elettrostatica e magnetostatica

Questo tutorial mostra il flusso di lavoro completo di un'analisi **Electro-statics** (elettrostatica) e **Magneto-statics** (magnetostatica), dal modello vuoto al report: una barra di rame viene collegata a una piccola tensione, si calcola la corrente che la attraversa e si valuta il campo magnetico di tale corrente.

I due tipi di problema lavorano sempre in coppia. **Electro-statics** calcola il potenziale elettrico, il campo elettrico, la densità di corrente e il calore Joule. **Magneto-statics** riceve la densità di corrente e valuta, con la legge di Biot-Savart, il campo magnetico che essa produce. L'ordine è importante, quindi il task di elettrostatica viene sempre risolto per primo.

I passi sono:

1. Creare una geometria
2. Impostare un problema
3. Risolvere il problema
4. Analizzare i risultati
5. Creare un report

La barra è lunga `0,1` `[m]` e ha una sezione quadrata di `0,01` `[m]` per `0,01` `[m]`. Con queste dimensioni i calcoli manuali alla fine dell'impostazione sono facili da seguire.

_Nota: i campi numerici usano il separatore decimale del sistema, ad es. `0,01` invece di `0.01` su un sistema con la virgola decimale. Le schermate di questo tutorial sono state acquisite su un sistema di questo tipo._

## 1. Creare una geometria

### 1.1 Creare un nuovo modello

**Menu:** _File -> Nuovo modello_

Inserire **Bar** come nome del modello (la descrizione è facoltativa) e fare clic su **OK**.

![Nuovo modello](image-EM-New_model.png)

Poiché al modello appena creato non è assegnato alcun problema, si apre la finestra di dialogo **Seleziona problema**. Fare clic su **Salta per ora**; il problema verrà selezionato nel [passo 2](#2-impostare-un-problema), quando la geometria sarà pronta.

### 1.2 Disegnare la barra

**Menu:** _Geometria -> Disegna -> Disegna esaedro_

Il pannello **Disegna oggetto** viene mostrato sul lato destro della finestra principale. Impostare i valori in modo che la barra sia disposta lungo l'asse X:

| Proprietà | Valore |
|---|---|
| Posizione | 0;0;0 |
| Dimensione X | 0,1 |
| Dimensione Y | 0,01 |
| Dimensione Z | 0,01 |
| Divisioni X | 10 |
| Divisioni Y | 1 |
| Divisioni Z | 1 |

Per modificare un valore fare doppio clic su di esso, digitare quello nuovo e premere _Invio_. Lasciare selezionato **Unisci nodi vicini**, fare clic su **OK** e poi rispondere **Sì** alla domanda **Disegnare gli oggetti?**.

![Disegna esaedro](image-EM-Draw_hexahedron.png)

La barra viene aggiunta al modello come un'unica entità **superficie** composta da elementi quadrilateri. Le dimensioni della barra sono visualizzate nell'area 3D.

### 1.3 Marcare le facce

Le condizioni al contorno possono essere assegnate solo alle entità e in questo momento tutte le facce della barra appartengono alla stessa entità **superficie**. Suddividerla in superfici logiche mediante la **marcatura**:

**Menu:** _Geometria -> Superficie -> Marca superficie_

Non è selezionato nulla, quindi è preselezionata l'opzione **Marca automaticamente tutte le entità**. Mantenere l'**Angolo di separazione** di `45` e fare clic su **Ok**. Le facce vengono raggruppate in base al loro angolo, ottenendo un'entità per ciascuna delle sei facce della barra.

![Marca superficie](image-EM-Mark_surface_dialog.png)

Espandere il gruppo **Superfici** nell'**albero del modello**. Le quattro facce lunghe (da **Surface 1** a **Surface 4**) sono composte da dieci elementi ciascuna, le due facce di estremità (**Surface 5** e **Surface 6**) da un solo elemento. Le due facce di estremità sono quelle che porteranno il potenziale elettrico: rinominarle facendo doppio clic sui loro nomi nell'**albero del modello**:

- **Surface 6**, la faccia in `x = 0`, in **Ground**
- **Surface 5**, la faccia in `x = 0.1`, in **Supply**

_Nota: se non si è sicuri di quale faccia si tratti, selezionare un'entità nell'**albero del modello** per vederla evidenziata nell'area 3D. Quale delle due sia l'una o l'altra non è importante per il risultato; ne dipende solo il segno del verso della corrente._

### 1.4 Generare la mesh di volume

Entrambi i tipi di problema vengono risolti su una mesh di volume.

**Menu:** _Geometria -> Volume -> Genera mesh tetraedrica_

I valori precompilati nella finestra di dialogo **Genera mesh 3D** (il generatore di mesh **Range**, elementi **lineari** e un **Volume massimo dell'elemento** di `1e-08` `[m^3]`) sono sufficienti. Fare clic su **OK**.

![Genera mesh 3D](image-EM-Generate_mesh_dialog.png)

Al termine della generazione, nell'**albero del modello** compare un nuovo gruppo **Volumi** con **Volume 1**. Con i valori precompilati il volume è composto da 1693 tetraedri e 517 nodi. Il messaggio sugli elementi quasi piatti nell'**Output dell'applicazione** è un avviso di qualità del generatore di mesh e può essere ignorato per questa semplice barra.

### 1.5 Salvare il modello

**Menu:** _File -> Salva modello_

La finestra di dialogo **Salva modello** propone il nome di file **Bar.json** e la cartella **data**. Fare clic su **Salva** per accettare.

## 2. Impostare un problema

### 2.1 Selezionare i tipi di problema

**Menu:** _Problema -> Seleziona problema_ (oppure il pulsante **Seleziona problema** nella barra degli strumenti o nel pannello destro)

Fare clic sul riquadro **Magneto-statics**. Il riquadro **Electro-statics** viene selezionato automaticamente e contrassegnato come **Richiesto**, perché il campo magnetico è calcolato dalla densità di corrente che solo il task di elettrostatica produce. L'**Ordine di risoluzione** mostrato sotto i riquadri è **Electro-statics -> Magneto-statics**. **Modal analysis** è contrassegnato come **Incompatibile**. Fare clic su **OK**.

![Seleziona problema](image-EM-Select_problem.png)

Nessuno dei due tipi di problema ha un solutore temporale, quindi nella scheda **Problema** non c'è nulla da configurare.

### 2.2 Assegnare il materiale

A tutte le entità del modello deve essere assegnato un materiale, alle superfici così come al volume. In caso contrario il solutore rifiuta di avviarsi con l'errore **Entità ... non ha alcun materiale assegnato.**

1. Nell'**albero del modello** fare clic su **Surface 1** e poi fare clic su **Volume 1** tenendo premuto _Maiusc_ per selezionare tutte le entità.
2. Aprire la scheda **Materiale** sul lato destro della finestra principale.
3. Selezionare **Copper** (rame).

![Materiale](image-EM-Material.png)

Selezionare **Copper** nell'elenco per vederne le proprietà. L'elettrostatica ne richiede tre:

| Proprietà | Valore per il rame | Utilizzo |
|---|---|---|
| Relative permittivity (permittività relativa) | `1` | determina il campo elettrico |
| Electrical conductivity (conducibilità elettrica) | `5,95948e+07` `[S/m]` | converte il campo in densità di corrente |
| Density (densità) | `8 960` `[kg/m^3]` | deve essere presente, non viene mai letta |

La magnetostatica non richiede alcuna proprietà del materiale: lavora nello spazio libero e usa solo la densità di corrente.

### 2.3 Assegnare le condizioni al contorno

L'unica condizione al contorno che rende risolvibile il problema è **Electric potential** (potenziale elettrico). Un potenziale è definito solo a meno di una costante additiva, quindi ne va imposto almeno uno, e per far scorrere una corrente servono due valori diversi. Assegnarli alle entità **superficie**:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Per ogni entità: selezionarla nell'**albero del modello**, aprire la scheda **Condizioni al contorno**, selezionare la casella **Electric potential**, selezionare la condizione per mostrarne il valore nella parte inferiore della scheda, quindi fare doppio clic sul valore, digitare quello nuovo e fare clic su un'area vuota della scheda per confermare. Un potenziale appena assegnato parte da `1` `[V]`.

![Condizioni al contorno](image-EM-Boundary_conditions.png)

Non assegnare una **Charge density** (densità di carica). Un conduttore con potenziali imposti alle estremità non porta carica spaziale, e il potenziale è quindi una retta tra le due estremità.

La magnetostatica non ha condizioni al contorno, iniziali o ambientali proprie. Le condizioni **Electric potential** e **Charge density** nell'elenco appartengono al task di elettrostatica e raggiungono il campo magnetico attraverso la densità di corrente.

### 2.4 Prevedere il risultato

Prima di risolvere, calcolare che cosa dovrebbe riportare il solutore. I numeri derivano dalla legge di Ohm per una barra uniforme di lunghezza `L` = 0,1 `[m]` e sezione `A` = 1e-4 `[m^2]` mantenuta a una differenza di potenziale `U` = 0,01 `[V]`, con la conducibilità del rame `sigma` = 5,95948e7 `[S/m]`:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

Vicino alla superficie, al centro di una faccia lunga, la densità di flusso magnetico è dell'ordine del valore di un conduttore tondo di raggio `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Poiché la sezione è quadrata e non tonda, il valore calcolato è un po' più basso.

La corrente è elevata perché una barra piena di rame è un conduttore eccellente e `0,01` `[V]` ai suoi capi sono praticamente un cortocircuito. Un modello elettrostatico calcola senza problemi situazioni che distruggerebbero il pezzo reale.

## 3. Risolvere il problema

**Menu:** _Soluzione -> Avvia solutore_

Il modello deve essere salvato prima che il solutore possa essere avviato. Un modello già salvato in precedenza viene salvato di nuovo automaticamente. Compare poi la finestra di dialogo **Avvia solutore**.

![Avvia solutore](image-EM-Start_solver.png)

La finestra elenca tre avvisi: **Electro-statics: Nessuna condizione al contorno implicita assegnata.**, **Magneto-statics: Nessuna condizione al contorno esplicita assegnata.** e **Magneto-statics: Nessuna condizione al contorno implicita assegnata.** Sono previsti per questa impostazione: si usano solo potenziali espliciti e la magnetostatica non richiede alcuna condizione al contorno. Fare clic su **OK** per avviare il solutore.

Il solutore viene eseguito in background e il suo output è mostrato nella scheda **Output del processo** sotto l'area 3D. I due task vengono risolti uno dopo l'altro: prima quello di elettrostatica, che stampa le statistiche del potenziale elettrico, del campo elettrico, della densità di corrente, dell'energia elettrica, della resistività elettrica e del calore Joule, poi quello di magnetostatica, che valuta l'integrale di Biot-Savart per le 1693 celle percorse da corrente nei 517 nodi e stampa le statistiche del campo magnetico. Il calcolo è terminato quando l'output finisce con **SOLVER - END**; su questa mesh richiede meno di un secondo.

![Output del processo](image-EM-Process_output.png)

I valori stampati dal task di elettrostatica sono quelli previsti nel passo 2.4: la mediana del campo elettrico è `0,1` `[V/m]`, la densità di corrente `5,95948e+06` `[A/m^2]`, la resistività elettrica `1,678e-08` `[V*m/A]` e il calore Joule `595948` `[W/m^3]`. Il minimo di queste variabili di elemento è `0`, perché gli elementi di una superficie con spessore nullo non portano corrente. Il massimo del campo magnetico è `0,0205` `[T]`.

L'output dell'ultimo calcolo può essere riesaminato in seguito con **Menu:** _Report -> File di log del solutore_.

Se **Magnetic field** (campo magnetico) risulta nullo e il log avvisa che nessun elemento porta corrente, verificare che i due potenziali siano diversi e che il materiale abbia una conducibilità elettrica.

## 4. Analizzare i risultati

I risultati si applicano nella scheda **Risultati** alle entità selezionate nell'**albero del modello**. Tornare alla scheda **Modello** sotto l'area 3D, deselezionare **Superfici**, selezionare la casella **Volumi** e selezionare **Volume 1**. Aprire la scheda **Risultati**. Il menu a discesa in alto elenca le variabili calcolate:

- **Electric potential - Scalare** (potenziale elettrico)
- **Electric field - Vettore [3]** (campo elettrico)
- **Current density - Vettore [3]** (densità di corrente)
- **Electric energy - Scalare** (energia elettrica)
- **Electrical resistivity - Scalare** (resistività elettrica)
- **Joule heat - Scalare** (calore Joule)
- **Magnetic field - Vettore [3]** (campo magnetico)

Ogni variabile conserva le proprie impostazioni di visualizzazione, quindi selezionare **Mappa colori** e **Mostra legenda** per ogni variabile che si vuole vedere e deselezionare **Mostra legenda** quando si passa a un'altra variabile, per evitare più legende nell'area 3D.

### 4.1 Potenziale elettrico

Scegliere **Electric potential - Scalare** e selezionare **Mappa colori** e **Mostra legenda**.

Il potenziale diminuisce linearmente da `10` `[mV]` all'estremità **Supply** a `0` all'estremità **Ground**, con piani equipotenziali perpendicolari all'asse della barra. Qualsiasi curvatura in questa barra uniforme indicherebbe che la mesh non è connessa come previsto.

![Potenziale elettrico](image-EM-Electric_potential.png)

### 4.2 Campo elettrico, densità di corrente, resistività e calore Joule

Scegliere le altre variabili allo stesso modo. **Electric field** e **Current density** sono variabili vettoriali calcolate sugli elementi, quindi ogni elemento è disegnato con un solo colore. Entrambe sono densità e non dipendono dalla dimensione dell'elemento, perciò l'intervallo dei colori arriva a `0,1` `[V/m]` e `5,95948e+06` `[A/m^2]`, come previsto nel passo 2.4. La barra è colorata uniformemente, poiché la corrente scorre in modo uniforme attraverso la sua sezione.

**Electrical resistivity** è la verifica più rapida che il materiale sia arrivato agli elementi. Vale `1/5,95948e7` = `1,678e-8` `[V*m/A]` su ogni elemento, qualunque sia il campo. **Joule heat** è la densità di potenza dissipata `sigma * E^2` = `5,95948e5` `[W/m^3]`; moltiplicata per il volume della barra (`1e-5` `[m^3]`) dà i `5,96` `[W]` del passo 2.4. Per usarla in un'analisi termica, aggiungere **Heat transfer** dopo **Electro-statics** nella finestra di dialogo **Seleziona problema**; vedere il tutorial **Multifisica**.

### 4.3 Campo magnetico

Scegliere **Magnetic field - Vettore [3]**. È memorizzato nei nodi, quindi ogni nodo ha un valore e il disegno è sfumato. Selezionare **Mappa colori** e **Mostra legenda**. L'intervallo dei colori va da circa `3,6e-8` `[T]` a `0,0205` `[T]`.

![Campo magnetico](image-EM-Magnetic_field.png)

Che cosa aspettarsi:

- Il campo **circola intorno alla barra**, perpendicolare alla corrente, nel verso della regola della mano destra.
- È **nullo sull'asse** (blu al centro delle facce di estremità) e cresce verso la superficie, dove è massimo, lungo la mezzeria delle facce lunghe.
- È **più debole vicino alle estremità** della barra che al centro. Il modello contiene solo la barra, quindi la corrente compare a un'estremità e scompare all'altra, e mancano i conduttori di alimentazione che chiuderebbero il circuito. Il risultato è il campo del solo conduttore modellato.
- Il valore massimo, `20,5` `[mT]`, è inferiore di circa il 15 % ai `24` `[mT]` stimati per un conduttore tondo nel passo 2.4, perché la sezione quadrata colloca gran parte della corrente più lontano dalla superficie rispetto a una tonda.

### 4.4 Campo vettoriale

Un campo vettoriale disegna una variabile vettoriale come frecce, mostrando così la circolazione del campo magnetico.

**Menu:** _Geometria -> Campo vettoriale -> Crea campo vettoriale_

Nell'**Editor del campo vettoriale** selezionare **Volume 1** nell'elenco **Modello** e **Magnetic field** nell'elenco **Variabili** (contiene le variabili vettoriali dell'entità: **Electric field**, **Current density** e **Magnetic field**), lasciare selezionato **Campo vettoriale 3D** e fare clic su **OK**.

![Crea campo vettoriale](image-EM-Create_vector_field.png)

Il campo vettoriale viene aggiunto all'**albero del modello** sotto **Campi vettoriali**. Deselezionare **Volumi**, selezionare la casella **Campi vettoriali** e selezionare **Magnetic field**. Selezionare **Mappa colori** e **Punte delle frecce** (in **Proprietà di visualizzazione** sotto l'albero) e, se le frecce sono troppo grandi, ridurre la **Scala di deformazione e frecce**.

![Campo vettoriale del campo magnetico](image-EM-Magnetic_vector_field.png)

Seguire gli stessi passi con **Current density** per vedere il verso della corrente, dall'estremità **Supply** all'estremità **Ground**.

## 5. Creare un report

Portare prima l'area 3D nello stato che si vuole pubblicare, perché il report ne contiene un'immagine: selezionare solo la casella **Volumi** (deselezionare **Campi vettoriali**), selezionare **Volume 1** e mostrare la variabile da presentare, qui **Magnetic field** con **Mappa colori** e **Mostra legenda**.

**Menu:** _Report -> Crea report_

Il programma può produrre report in più formati (HTML, Markdown, ODT e PDF), tutti selezionati per impostazione predefinita. Questa volta basta produrre solo un documento **PDF**: deselezionare tutti i formati tranne **Portable Document Format(PDF)** e fare clic su **Ok**.

![Crea report](image-EM-Create_report.png)

Una volta creato il report, viene mostrato il messaggio **Documents have been generated.** (I documenti sono stati generati). Chiuderlo facendo clic su **OK**.

![Report creato](image-EM-Create_report-done.png)

I documenti creati non vengono visualizzati automaticamente. Per vederli aprire la scheda **Documenti** sul lato sinistro della finestra principale, dove sono elencati sotto il nome del modello (**Bar**): il report (**Bar.pdf**) in **Documenti** e l'immagine dell'area 3D usata nel report (**Bar-00000001.png**) in **Immagini**. Fare doppio clic sul documento da visualizzare.

![Albero dei documenti](image-EM-Document_tree.png)

Il menu **Report** offre viste più specifiche utilizzabili insieme al report: **Statistiche del modello**, **File di log del solutore**, **Convergenza del solutore** e **Punti di monitoraggio**.

## 6. Risoluzione dei problemi

| Sintomo | Causa |
|---|---|
| **Entità ... non ha alcun materiale assegnato.** all'avvio del solutore | a ogni entità deve essere assegnato un materiale, alle superfici così come al volume |
| La soluzione dell'elettrostatica non converge | non è assegnata alcuna condizione **Electric potential** |
| L'intera barra è a un solo potenziale | è stato assegnato un solo potenziale, oppure entrambi hanno lo stesso valore |
| **Entità ha un materiale assegnato a cui mancano proprietà richieste.** | al materiale manca la permittività relativa, la conducibilità elettrica o la densità |
| Il potenziale è nullo tranne che sulle facce imposte | l'entità ha permittività relativa nulla, quindi non ha rigidezza |
| La resistività elettrica è nulla ovunque | la conducibilità elettrica è nulla, quindi non scorre corrente |
| Il campo magnetico è nullo ovunque | nessuna densità di corrente: i potenziali sono uguali o il materiale non ha conducibilità elettrica |
| **Electro-statics** non può essere deselezionato da solo | previsto, **Magneto-statics** lo richiede |
| Il campo magnetico è più debole alle estremità della barra | previsto, il percorso della corrente è aperto, vedere 4.3 |

## 7. Come proseguire

- I manuali teorici **Elettrostatica** e **Magnetostatica** descrivono le equazioni, tutti gli input e le limitazioni di entrambi i solutori e mostrano come si verifica il campo magnetico lontano dal conduttore.
- Il tutorial **Multifisica** concatena **Electro-statics** con **Heat transfer** e **Stress analysis** per mostrare l'effetto termico della corrente.
- I valori in un punto possono essere letti con i **punti di monitoraggio**, definiti con **Menu:** _Problema -> Definisci punti di monitoraggio_ e mostrati con **Menu:** _Report -> Punti di monitoraggio_.
- Il campo magnetico può essere mostrato nello spazio intorno al conduttore creando la mesh di una regione d'aria come entità volume separata, con un materiale privo di conducibilità elettrica; vedere la sezione **Risultati e record** del manuale **Magnetostatica**.
