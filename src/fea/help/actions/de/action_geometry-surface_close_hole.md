# Loch schließen

Schließt ein Loch in der Fläche.

Um ein Loch zu schließen, muss zuerst seine Kante ausgewählt (angewählt) werden.

![Loch in der Fläche](image-surface_hole.png)

Um eine Kante anzuwählen, halten Sie **Strg + Umschalt** (**⌘ Command + ⇧ Shift** unter macOS) gedrückt und klicken auf den Rand des Lochs. Eine Kante genügt, der Rest des Randes wird automatisch gefunden. Löcher werden einzeln geschlossen.

Das Loch wird mit Dreiecken gefüllt, die nur die vorhandenen Knoten an seinem Rand verwenden. Ebene Löcher liefern das beste Ergebnis; bei einem großen gekrümmten Loch folgt der neue Teil der Krümmung nicht. Die Form der neuen Elemente lässt sich mit **Fläche neu vernetzen** verbessern.

Nur eine geschlossene Fläche kann mit einem Volumennetz gefüllt werden. Die Änderung kann mit **Rückgängig** zurückgenommen werden.
