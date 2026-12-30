# Materiale

Un **materiale** è un insieme di proprietà del materiale rilevanti per un dato **tipo di problema**. I valori di ogni proprietà possono dipendere dalla temperatura.

## Assegnazione di un materiale

1. Selezionare una o più entità nell'**albero del modello**.
2. Aprire la scheda **Materiale** sul lato destro della finestra principale.
3. Selezionare la casella davanti al nome del materiale per assegnarlo alle entità selezionate.

![Materiale](image-Material.png)

I materiali che contengono tutte le proprietà richieste dai **tipi di problema** selezionati sono elencati in **grassetto**, tutti gli altri in _corsivo_.

_Nota: a tutte le entità del modello deve essere assegnato un materiale._

## Proprietà del materiale

Le proprietà del materiale selezionato sono elencate nella parte inferiore della scheda **Materiale**. Un valore può essere modificato direttamente nella colonna **Valore**. Usare i pulsanti **Aggiungi** e **Rimuovi** per aggiungere o rimuovere una proprietà.

Per rendere una proprietà dipendente dalla temperatura, espanderla e fare clic su **Modifica valori dipendenti dalla temperatura** per inserire una tabella di valori per determinate temperature. Una proprietà con valori dipendenti dalla temperatura è disattivata nella colonna **Valore** e può essere modificata solo in tale tabella.

## Database dei materiali

L'elenco dei materiali è un database condiviso da tutti i modelli. Ogni materiale è salvato in un proprio file, indicato nella colonna **File**. Usare il pulsante **Nuovo** per creare un nuovo materiale e il pulsante **Elimina** per eliminare quello selezionato. Le modifiche alle proprietà di un materiale vengono salvate nel database. Il formato del file è descritto in [Specifica del file JSON del materiale](general_Material_JSON_specification.md).
