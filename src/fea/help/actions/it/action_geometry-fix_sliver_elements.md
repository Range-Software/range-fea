# Correggi elementi degeneri

Trova gli elementi degeneri e li corregge automaticamente.

Un elemento è considerato degenere quando il suo angolo minimo è inferiore all'**Angolo di degenerazione**, oppure quando alcuni dei suoi nodi d'angolo coincidono.

* **Triangoli e quadrilateri** - l'angolo minimo ai vertici.
* **Tetraedri** - il minimo tra gli angoli ai vertici delle loro facce e gli angoli diedri tra le facce. Un tetraedro piatto viene trovato anche quando tutti i suoi spigoli hanno lunghezza simile.

Un elemento degenere viene corretto invertendo o comprimendo i suoi bordi, solo se la forma della superficie viene preservata. Gli elementi che non possono essere corretti in questo modo vengono mantenuti e il loro numero è riportato nell'output dell'applicazione; per rimuoverli usare **Rigenera mesh superficie**.

L'angolo iniziale è il valore con cui gli elementi degeneri sono evidenziati nel modello, impostato nelle *Impostazioni dell'applicazione* come *Evidenzia elementi degeneri sotto l'angolo* (predefinito 5°). Mentre l'angolo viene modificato, la finestra mostra quanti elementi sono degeneri e l'angolo minimo e mediano degli elementi del modello.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  dove: α = angolo minimo
```
