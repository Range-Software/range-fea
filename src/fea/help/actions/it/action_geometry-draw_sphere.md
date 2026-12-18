# Disegna sfera

Disegna un oggetto **sfera**.


Un oggetto **sfera** è un'entità superficie composta da **elementi triangolari**.

- **Posizione** - centro della sfera.
- **Raggio** - raggio in metri.
- **Raffinamento** - numero di passi di raffinamento, da 1 a 5. Ogni passo divide tutti i triangoli in altri più piccoli: la sfera è più rotonda, ma il numero di elementi cresce rapidamente.

L'oggetto contiene solo la superficie. Per riempirlo di elementi di volume, usare **Genera mesh tetraedrica**.

L'oggetto viene prima solo preparato: è mostrato nell'area 3D e nel pannello **Disegna oggetto**, dove i suoi parametri si modificano con un doppio clic. Si possono preparare più oggetti prima di aggiungerli. **OK** aggiunge tutti gli oggetti preparati ai modelli selezionati, **Annulla** li scarta. Se **Unisci nodi vicini** è selezionato, i nodi che si trovano nella stessa posizione vengono uniti, così i nuovi oggetti risultano collegati alla geometria esistente.
