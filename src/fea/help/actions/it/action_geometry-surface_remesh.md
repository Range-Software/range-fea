# Rigenera mesh superficie

Questa azione sostituisce gli elementi delle superfici selezionate con elementi ben formati, piccoli nelle zone curve e grandi in quelle piane. Usarla prima di generare una mesh di volume quando una superficie contiene molti elementi a scheggia, tipicamente strisce lunghe e strette su cilindri e raccordi di modelli importati. **Ricostruisci superficie** non può rimuoverli, perché mantiene i nodi esistenti e unisce solo le zone piane.

Gli spigoli vengono divisi, contratti e scambiati e i nodi vengono spostati lungo la superficie originale. La forma viene conservata entro la **Deviazione massima**. Gli spigoli vivi, i confini tra superfici e i nodi e gli spigoli condivisi con altre entità (punti, linee, superfici non selezionate) vengono mantenuti, le superfici chiuse restano chiuse e non si creano nuove autointersezioni. Dove ciò non è possibile, vengono mantenuti gli elementi originali e il loro numero viene scritto nell'output dell'applicazione.

* **Lunghezza minima del bordo** - lunghezza obiettivo dello spigolo nelle zone fortemente curve.
* **Lunghezza massima del bordo** - lunghezza obiettivo dello spigolo nelle zone piane.
* **Deviazione massima** - distanza massima tra la superficie originale e quella nuova. Valori minori danno più elementi nelle zone curve. Sotto viene mostrato il valore rispetto alla dimensione delle superfici selezionate.
* **Angolo di spigolo vivo** - gli spigoli con un angolo maggiore tra le normali degli elementi vicini vengono mantenuti.

Le lunghezze degli spigoli sono obiettivi: alcuni spigoli sono più corti o più lunghi dove lo richiedono gli spigoli vivi o la deviazione massima. I valori predefiniti sono relativi alla dimensione delle superfici selezionate. Per ottenere meno elementi, aumentare la deviazione massima e la lunghezza minima dello spigolo.

Selezionare tutte le superfici di un corpo, in modo che vengano rigenerati anche i confini tra di esse. Gli spigoli condivisi con superfici non selezionate non vengono modificati e accanto a essi possono rimanere elementi stretti. Vengono elaborati solo triangoli lineari e la mesh di volume deve essere prima rimossa.
