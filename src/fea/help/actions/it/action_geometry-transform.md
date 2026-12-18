# Scala, trasla, ruota

Applica operazioni geometriche alla geometria del modello selezionata.


Se è attivo **Estrudi nodi**, è possibile creare superfici estruse e di rivoluzione.

I valori si impostano nelle schede **Scala**, **Ruota** e **Trasla**. Se combinati, la geometria viene prima ruotata, poi scalata e infine traslata. Scalare è utile per convertire le unità, per esempio la scala 0,001 converte i millimetri in metri.

**Applica a** determina quali entità vengono modificate: tutte, quelle selezionate nell'albero del modello, quelle contrassegnate nell'area 3D o quelle visibili. Se viene modificata solo una parte del modello, sono disponibili queste opzioni:

- **Includi nodi condivisi** - vengono spostati anche i nodi condivisi con il resto del modello. Altrimenti restano al loro posto.
- **Stacca/separa nodi condivisi** - la parte modificata viene separata dal resto del modello.
- **Estrudi nodi** - lo spazio tra la posizione originale e quella nuova viene riempito con nuovi elementi. **Passi di estrusione** è il numero dei loro strati; le forme di rivoluzione richiedono più passi per essere lisce.

La modifica può essere annullata con **Annulla**.
