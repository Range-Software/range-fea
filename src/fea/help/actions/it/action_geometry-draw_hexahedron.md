# Disegna esaedro

Disegna un oggetto **esaedro**.


Un oggetto **esaedro** è un'entità superficie composta da almeno 6 **elementi quadrilateri**.


Il numero di elementi è determinato dal numero di divisioni assiali.

- **Posizione** - posizione del blocco nello spazio.
- **Dimensione X**, **Dimensione Y**, **Dimensione Z** - dimensioni in metri. Valori uguali creano un cubo.
- **Divisioni X**, **Divisioni Y**, **Divisioni Z** - numero di elementi lungo ogni spigolo.

L'oggetto contiene solo la superficie. Per riempirlo di elementi di volume, usare **Genera mesh tetraedrica**.

L'oggetto viene prima solo preparato: è mostrato nell'area 3D e nel pannello **Disegna oggetto**, dove i suoi parametri si modificano con un doppio clic. Si possono preparare più oggetti prima di aggiungerli. **OK** aggiunge tutti gli oggetti preparati ai modelli selezionati, **Annulla** li scarta. Se **Unisci nodi vicini** è selezionato, i nodi che si trovano nella stessa posizione vengono uniti, così i nuovi oggetti risultano collegati alla geometria esistente.
