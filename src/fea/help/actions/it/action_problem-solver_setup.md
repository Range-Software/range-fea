# Configura il solutore matriciale dei problemi

Configura i dettagli del solutore matriciale per il modello selezionato. Le opzioni possono variare in base al **tipo di problema** applicato.

Il solutore trasforma un problema in un grande sistema di equazioni lineari, risolto per iterazioni. Si usano due metodi:

- **CG** - per esempio calore, tensioni, elettrostatica e problemi di potenziale.
- **GMRES** - per esempio flusso di fluidi, irraggiamento termico, e calore o particelle trasportate da un fluido. Il suo lavoro è diviso in **Numero di iterazioni interne** e **Numero di iterazioni esterne**. Più iterazioni interne aiutano a raggiungere la convergenza, ma richiedono più memoria. Il valore predefinito è di 200 iterazioni interne. Il loro numero viene ridotto, e il log lo segnala, quando occuperebbero più di un quarto della memoria del computer. I modelli salvati con versioni precedenti mantengono il loro numero, di solito 10, che spesso è troppo basso.

Impostazioni comuni:

- **Valore di convergenza** - le iterazioni terminano quando l'errore scende sotto questo valore. L'errore è il residuo delle equazioni rispetto al loro termine noto (carichi, sorgenti e valori prescritti). Un valore minore è più preciso, ma più lento.
- **Frequenza di output del solutore** - con quale frequenza viene mostrato l'avanzamento.

I valori predefiniti sono adatti alla maggior parte dei problemi. Se il solutore non converge, verificare la qualità della mesh e le condizioni al contorno prima di aumentare il numero di iterazioni.

Il log del solutore mostra un avviso quando le iterazioni terminano con un errore superiore al valore di convergenza. Il risultato può allora essere impreciso. In un gruppo di task con più iterazioni, gli avvisi delle prime non hanno conseguenze se le ultime non ne hanno.
