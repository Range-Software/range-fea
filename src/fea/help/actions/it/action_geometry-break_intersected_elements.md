# Separa elementi intersecanti

Trova gli elementi di superficie che si intersecano e li separa (ripara).

Gli elementi che si incrociano vengono divisi lungo la loro intersezione, così le superfici vi condividono nodi e spigoli. Su una superficie con elementi intersecanti non si può generare correttamente una mesh di volume.

**Numero di iterazioni** limita quante volte la ricerca viene ripetuta, poiché la divisione può rivelare altre intersezioni. Il valore predefinito è 3. Se restano intersezioni, eseguire di nuovo l'azione con un valore maggiore. Verificare il risultato con **Trova elementi intersecanti**.

La divisione può creare elementi piccoli o stretti. Usare **Rigenera mesh superficie** per migliorarli. La modifica può essere annullata con **Annulla**.
