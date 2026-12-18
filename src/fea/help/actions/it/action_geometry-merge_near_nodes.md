# Unisci nodi vicini

Unisce in un solo nodo i nodi la cui distanza reciproca è inferiore alla tolleranza specificata.

Impostare la **Tolleranza** in metri. La finestra propone la più piccola distanza tra nodi trovata nel modello. L'azione viene applicata a tutti i modelli selezionati.

L'unione collega superfici che si toccano soltanto e chiude fessure strette, cosa spesso necessaria con la geometria importata da file STL. **Se la tolleranza è troppo grande**, i piccoli dettagli del modello vanno persi. Iniziare con un valore piccolo e aumentarlo gradualmente.

Il numero di nodi uniti viene scritto nell'output dell'applicazione. La modifica può essere annullata con **Annulla**.
