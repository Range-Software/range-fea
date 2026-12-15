# Fläche neu vernetzen

Diese Aktion ersetzt die Elemente der ausgewählten Flächen durch gut geformte Elemente, klein in gekrümmten und groß in ebenen Bereichen. Verwenden Sie sie vor dem Erzeugen eines Volumennetzes, wenn eine Fläche viele degenerierte Elemente enthält, typischerweise lange schmale Streifen auf Zylindern und Verrundungen importierter Modelle.

Die Form bleibt innerhalb der **Maximalen Abweichung** erhalten. Scharfe Kanten, Flächenränder sowie mit anderen Objekten gemeinsame Knoten und Kanten bleiben erhalten, geschlossene Flächen bleiben geschlossen. Es werden nur lineare Dreiecke verarbeitet, und das Volumennetz muss zuvor entfernt werden.

* **Minimale Kantenlänge** - angestrebte Kantenlänge in stark gekrümmten Bereichen.
* **Maximale Kantenlänge** - angestrebte Kantenlänge in ebenen Bereichen.
* **Maximale Abweichung** - größter Abstand zwischen der ursprünglichen und der neuen Fläche. Kleinere Werte ergeben mehr Elemente in gekrümmten Bereichen.
* **Winkel scharfer Kanten** - Kanten mit einem größeren Winkel zwischen den Normalen benachbarter Elemente bleiben erhalten.

Wählen Sie alle Flächen eines Körpers aus, damit auch die Ränder zwischen ihnen neu vernetzt werden.
