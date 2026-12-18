# Apri modello
Apre un modello salvato in precedenza.

Oltre ai file di modello Range, è possibile aprire geometrie nei formati RAW, STL e STEP (*.step, *.stp). I solidi e i gusci dei file STEP vengono triangolati, ogni corpo diventa una superficie separata e le coordinate vengono convertite in metri.

Il modello aperto viene aggiunto alla sessione corrente, i modelli già aperti restano aperti. Se il file è stato creato da una versione più recente del programma, è richiesta una conferma, perché alcuni dati potrebbero non essere letti correttamente.

Dopo aver aperto una geometria importata si consiglia di verificarla con **Trova elementi intersecanti** e **Trova elementi degeneri**. I file RAW e STL non contengono unità e le loro coordinate sono interpretate come metri; per convertirle usare **Scala, trasla, ruota**.
