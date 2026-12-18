# Vereinigung

Die Vereinigung ist eine boolesche Operation zwischen zwei sich schneidenden Flächen, deren Ergebnis eine einzige Fläche ist.


Alle Elemente, die innerhalb einer geschlossenen Fläche liegen, werden entfernt.

Es können beliebig viele Flächen auf einmal vereinigt werden, im Modellbaum müssen jedoch mindestens zwei ausgewählt sein. Das Ergebnis umschließt den Raum aller Flächen, innere Wände werden entfernt. Die Flächen-Entitäten bleiben erhalten, sodass ihnen weiterhin unterschiedliche Randbedingungen zugewiesen werden können.

Alle ausgewählten Flächen müssen zu einem Modell gehören und jede von ihnen muss geschlossen sein, ohne Löcher. Ist eine Fläche nicht geschlossen, verwenden Sie zuerst **Loch schließen** oder **Nahe Knoten zusammenführen**.

Sich schneidende Elemente werden zuerst entlang des Schnitts aufgetrennt, danach werden die überflüssigen entfernt. Die Änderung kann mit **Rückgängig** zurückgenommen werden.
