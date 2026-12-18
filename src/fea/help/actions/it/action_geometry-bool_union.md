# Unione

L'unione è un'operazione booleana tra due superfici che si intersecano, il cui risultato è un'unica superficie.


Tutti gli elementi che si trovano all'interno di una superficie chiusa vengono rimossi.

Si può unire un numero qualsiasi di superfici in una volta, ma almeno due devono essere selezionate nell'albero del modello. Il risultato racchiude lo spazio di tutte e le pareti interne vengono rimosse. Le entità superficie vengono mantenute, quindi è ancora possibile assegnare loro condizioni al contorno diverse.

Tutte le superfici selezionate devono appartenere a un solo modello e ciascuna deve essere chiusa, senza fori. Se una superficie non è chiusa, usare prima **Chiudi foro** o **Unisci nodi vicini**.

Gli elementi intersecanti vengono prima divisi lungo l'intersezione, poi vengono rimossi quelli superflui. La modifica può essere annullata con **Annulla**.
