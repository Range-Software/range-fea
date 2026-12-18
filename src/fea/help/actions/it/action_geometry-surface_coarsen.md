# Semplifica superficie

Questa azione semplifica le superfici selezionate rimuovendo gli elementi piccoli. Un elemento il cui spigolo più corto è inferiore a **Lunghezza del bordo**, o la cui area è inferiore a **Area dell'elemento**, viene rimosso unendo i due nodi del suo spigolo più corto. L'operazione si ripete finché non è più possibile rimuovere alcun elemento di questo tipo.

La forma della superficie può cambiare di metà di **Lunghezza del bordo** (o dello spigolo di un triangolo equilatero con la **Area dell'elemento**, se è più lungo). Gli elementi vengono mantenuti se la loro rimozione modificherebbe maggiormente la forma, ripiegherebbe la superficie o la strapperebbe; il loro numero viene scritto nell'output dell'applicazione. Per semplificare una superficie senza cambiarne la forma usare **Ricostruisci superficie**. Per sostituire elementi di forma scadente usare **Rigenera mesh superficie**.

* **Lunghezza del bordo** - vengono rimossi gli elementi il cui spigolo più corto è inferiore a questo valore.
* **Area dell'elemento** - vengono rimossi gli elementi con un'area inferiore a questo valore.

Per inquadrare i valori, la finestra di dialogo mostra la dimensione delle superfici selezionate, il numero dei loro elementi e l'intervallo e la mediana degli spigoli più corti e delle aree degli elementi. Sotto ogni valore mostra, durante la digitazione, quanti elementi sono al di sotto di esso e, per l'area, anche lo spigolo di un triangolo equilatero con quell'area. Viene mostrato anche il numero di elementi rimossi nel primo passaggio; altri possono essere rimossi nei passaggi successivi, poiché i nodi uniti modificano ciò che li circonda, e alcuni elementi possono essere mantenuti.
