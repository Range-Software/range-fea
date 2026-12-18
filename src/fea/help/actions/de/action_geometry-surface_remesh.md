# Fläche neu vernetzen

Diese Aktion ersetzt die Elemente der ausgewählten Flächen durch gut geformte, kleine in gekrümmten und große in ebenen Bereichen. Verwenden Sie sie vor dem Erzeugen eines Volumennetzes, wenn eine Fläche viele Splitterelemente enthält, typischerweise lange schmale Streifen auf Zylindern und Verrundungen importierter Modelle. **Fläche rekonstruieren** kann diese nicht entfernen, da es vorhandene Knoten behält und nur ebene Bereiche zusammenführt.

Kanten werden geteilt, zusammengezogen und gekippt, und Knoten werden entlang der ursprünglichen Fläche verschoben. Die Form bleibt innerhalb der **Maximale Abweichung** erhalten. Scharfe Kanten, Grenzen zwischen Flächen sowie mit anderen Entitäten (Punkten, Linien, nicht ausgewählten Flächen) geteilte Knoten und Kanten bleiben erhalten, geschlossene Flächen bleiben geschlossen, und es entstehen keine neuen Selbstdurchdringungen. Wo dies nicht erreicht werden kann, bleiben die ursprünglichen Elemente erhalten, und ihre Anzahl wird in die Anwendungsausgabe geschrieben.

* **Minimale Kantenlänge** - angestrebte Kantenlänge in stark gekrümmten Bereichen.
* **Maximale Kantenlänge** - angestrebte Kantenlänge in ebenen Bereichen.
* **Maximale Abweichung** - maximaler Abstand zwischen der ursprünglichen und der neuen Fläche. Kleinere Werte ergeben mehr Elemente in gekrümmten Bereichen. Darunter wird der Wert im Verhältnis zur Größe der ausgewählten Flächen angezeigt.
* **Winkel scharfer Kanten** - Kanten mit einem größeren Winkel zwischen den Normalen benachbarter Elemente bleiben erhalten.

Kantenlängen sind Zielwerte: Einige Kanten sind kürzer oder länger, wo scharfe Kanten oder die maximale Abweichung es erfordern. Die Standardwerte sind relativ zur Größe der ausgewählten Flächen. Für weniger Elemente erhöhen Sie die maximale Abweichung und die minimale Kantenlänge.

Wählen Sie alle Flächen eines Körpers aus, damit auch die Grenzen zwischen ihnen neu vernetzt werden. Mit nicht ausgewählten Flächen geteilte Kanten werden nicht verändert, und neben ihnen können schmale Elemente verbleiben. Nur lineare Dreiecke werden verarbeitet, und das Volumennetz muss zuvor entfernt werden.
