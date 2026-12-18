# Configura il solutore matriciale dei problemi

Configura i dettagli del solutore matriciale per il modello selezionato. Le opzioni possono variare in base al **tipo di problema** applicato.

Il solutore trasforma un problema in un grande sistema di equazioni lineari, risolto per iterazioni. Si usano due metodi:

- **CG** - per esempio calore, tensioni, elettrostatica e problemi di potenziale.
- **GMRES** - per esempio flusso di fluidi e calore o particelle trasportate da un fluido. Il suo lavoro è diviso in **Numero di iterazioni interne** e **Numero di iterazioni esterne**. Più iterazioni interne aiutano a raggiungere la convergenza, ma richiedono più memoria.

Impostazioni comuni:

- **Valore di convergenza** - le iterazioni terminano quando l'errore scende sotto questo valore. Un valore minore è più preciso, ma più lento.
- **Frequenza di output del solutore** - con quale frequenza viene mostrato l'avanzamento.

I valori predefiniti sono adatti alla maggior parte dei problemi. Se il solutore non converge, verificare la qualità della mesh e le condizioni al contorno prima di aumentare il numero di iterazioni.
