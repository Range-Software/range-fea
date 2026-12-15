# Rigenera mesh superficie

Questa azione sostituisce gli elementi delle superfici selezionate con elementi di buona forma, piccoli nelle zone curve e grandi nelle zone piane. Usarla prima di generare una mesh di volume quando una superficie contiene molti elementi degeneri, tipicamente strisce lunghe e strette su cilindri e raccordi di modelli importati.

La forma viene preservata entro la **Deviazione massima**. Gli spigoli vivi, i bordi delle superfici e i nodi e bordi condivisi con altre entità vengono preservati e le superfici chiuse restano chiuse. Vengono elaborati solo triangoli lineari e la mesh di volume deve essere prima rimossa.

* **Lunghezza minima del bordo** - lunghezza desiderata del bordo nelle zone molto curve.
* **Lunghezza massima del bordo** - lunghezza desiderata del bordo nelle zone piane.
* **Deviazione massima** - distanza massima tra la superficie originale e quella nuova. Valori più piccoli danno più elementi nelle zone curve.
* **Angolo di spigolo vivo** - vengono preservati i bordi con un angolo maggiore tra le normali degli elementi vicini.

Selezionare tutte le superfici di un corpo, in modo che vengano rigenerati anche i bordi tra di esse.
