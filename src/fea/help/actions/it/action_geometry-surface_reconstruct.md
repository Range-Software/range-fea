# Ricostruisci superficie

Questa azione triangola di nuovo le superfici selezionate. Unisce gli elementi complanari, rimuove i nodi che non definiscono la forma (nodi all'interno di regioni piane e su spigoli rettilinei) e rimuove gli elementi minuscoli e quelli a scheggia.

I nodi esistenti non vengono mai spostati; nuovi nodi sono creati solo dall'opzione della mesh di qualità. I nodi e gli spigoli condivisi con altre entità (punti, linee, superfici non selezionate) vengono mantenuti, le superfici chiuse restano chiuse e non si creano nuove autointersezioni. Vengono elaborati solo triangoli lineari e la mesh di volume deve essere prima rimossa.

* **Tolleranza angolare** - angolo massimo tra le normali di elementi complanari e tra le direzioni di spigoli collineari.
* **Tolleranza di distanza** - distanza massima di un nodo da un piano (una retta) perché sia considerato complanare (collineare).
* **Lunghezza minima del bordo** - gli spigoli più corti di questo valore vengono contratti. I dettagli più piccoli di questo valore possono scomparire.
* **Angolo di degenerazione** - gli elementi il cui angolo minore è inferiore a questo valore sono considerati schegge.
* **Triangolazione di Delaunay** - conclude con una triangolazione di Delaunay della superficie: gli spigoli i cui angoli opposti sommati superano 180 gradi vengono scambiati, purché la forma sia conservata entro la tolleranza di distanza.
* **Mesh di qualità (inserisci nodi)** - inserisce nuovi nodi (raffinamento di Delaunay) in modo che l'angolo minore degli elementi sia almeno **Angolo di qualità** e gli spigoli non superino **Lunghezza massima del bordo** (zero significa nessun limite). I nuovi nodi sono posti sulla superficie esistente e sugli spigoli vivi rettilinei, quindi la forma viene conservata. Gli spigoli condivisi con entità non selezionate non vengono divisi. Le superfici curve composte da faccette inclinate singolarmente possono essere migliorate solo in parte: le faccette strette più lunghe della lunghezza massima dello spigolo non vengono divise, perché i loro pezzi sarebbero schegge. Per queste usare **Rigenera mesh superficie**.

Le tolleranze predefinite sono relative alla dimensione delle superfici selezionate. Tolleranze maggiori producono superfici più semplificate.

Per inquadrare i valori, la finestra di dialogo mostra la dimensione delle superfici selezionate, il numero dei loro elementi e l'intervallo e la mediana delle lunghezze degli spigoli e degli angoli minori degli elementi. Sotto ogni valore mostra, durante la digitazione, che cosa significa per le superfici selezionate: quanti elementi vicini sono trattati come complanari, la tolleranza di distanza rispetto alla dimensione delle superfici selezionate, quanti spigoli verranno contratti, quanti elementi sono schegge e quanti elementi e spigoli non rispettano ancora l'angolo di qualità e la lunghezza massima dello spigolo.
