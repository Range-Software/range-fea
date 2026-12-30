# Apri modello
Apre un modello salvato in precedenza.

Oltre ai file di modello Range, è possibile aprire geometrie nei formati RAW, STL e STEP (*.step, *.stp). I solidi e i gusci dei file STEP vengono triangolati, ogni corpo diventa una superficie separata e le coordinate vengono convertite in metri.

Se la sessione contiene già dei modelli, il programma chiede se sostituirli con il modello aperto (**Sostituisci**) o aggiungerlo a essi (**Aggiungi**). I modelli sostituiti vengono chiusi e le loro modifiche non salvate vanno perse, ma solo dopo che il nuovo modello è stato caricato correttamente. I modelli non possono essere sostituiti mentre il solutore è in esecuzione. Se il file è stato creato da una versione più recente del programma, è richiesta una conferma, perché alcuni dati potrebbero non essere letti correttamente.

Dopo aver aperto una geometria importata si consiglia di verificarla con **Trova elementi intersecanti** e **Trova elementi degeneri**. I file RAW e STL non contengono unità e le loro coordinate sono interpretate come metri; per convertirle usare **Scala, trasla, ruota**.
