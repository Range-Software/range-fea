# Tetraedernetz erzeugen

Erzeugt ein Volumennetz (Tetraedernetz).


Ein **Volumennetz** wird für die meisten **Problemtypen** benötigt.


Der 3D-Netzgenerator kann ein Netz nur erzeugen, wenn:
1. das Modell eine geschlossene (wasserdichte) Fläche enthält,
2. sich die Flächenelemente nicht gegenseitig schneiden.

Eine Fläche mit vielen Splitterelementen führt zu vielen kleinen und schlecht geformten Volumenelementen, und die Erzeugung kann sehr lange dauern oder fehlschlagen. Sind mehr als 1 % der Elemente Splitterelemente, wird vor der Netzerzeugung eine Warnung angezeigt, mit der Möglichkeit, zuerst **Fläche neu vernetzen** zu öffnen. Erzeugen Sie das Volumennetz nach Abschluss der Neuvernetzung erneut.


Um mehrere Volumennetze für ein Verbundwerkstoffmodell zu erzeugen, muss eine Trennfläche enthalten sein.


Das Netz wird vom Netzgenerator **Range** erzeugt, der als Teil von Range FEA entwickelt wurde. Er verlangt, dass Flächenelemente dort, wo sie sich berühren, ganze Kanten teilen.

Die Algorithmen des Range-Generators, Qualitätskriterien, Einschränkungen und ein ausgearbeitetes Beispiel finden Sie unter [Range-Netzgenerator - Theoriehandbuch und Benutzerhandbuch](../../theory/de/theory_range_mesh.md).

## Benutzeroberfläche

![Dialog Netz erzeugen](image-Generate_mesh_dialog.png)

- **Elementordnung** - Ordnung der erzeugten Elemente.
    - **Linear (erste Ordnung)** - Elemente mit Knoten nur in den Ecken.
    - **Quadratisch (zweite Ordnung)** - Elemente mit einem zusätzlichen Knoten in der Mitte jeder Kante: 10-Knoten-Tetraeder, 6-Knoten-Dreiecke und 3-Knoten-Linien. Die Kanten bleiben gerade, sodass sich die Form des Modells nicht ändert. Hat das Modell bereits ein Volumennetz, ist die Ordnung seiner Elemente vorausgewählt.
- **Flächenintegrität prüfen** - nützlich beim Erzeugen eines 3D-Netzes aus einem Flächenmodell. Erkennt Fehler und mögliche Probleme des Flächennetzes.
- **Netz rekonstruieren (vorhandene Knoten wiederverwenden)** - behält die vorhandenen Knoten und fügt nur bei Bedarf neue hinzu.
- **Berechnete Ergebnisse beibehalten** - alle berechneten Ergebnisse werden auf die neuen Knoten und Elemente abgebildet/interpoliert.
- **Qualitätsnetz** - erzeugt ein 3D-Netz, das die Qualitätskriterien erfüllt.
    - **Maximales Elementvolumen** - maximales Volumen jedes erzeugten Elements. Kein Element sollte ein größeres Volumen als angegeben haben. Unter dem Feld zeigt der Dialog die Kantenlänge eines regelmäßigen Tetraeders mit diesem Volumen und einen geschätzten Bereich für die Anzahl der erzeugten Elemente (typischerweise etwa das Doppelte des eingeschlossenen Volumens geteilt durch das maximale Elementvolumen). Dünne Teile, kleine Details und eine feine Flächentriangulierung ergeben mehr Elemente als geschätzt.
    - **Netzgrößenfunktion erzeugen** - verfeinert dort, wo sich das ausgewählte Ergebnis pro Längeneinheit schnell ändert, einschließlich Änderungen der Vektorrichtung. Bereiche mit konstantem Ergebnis oder vernachlässigbarem Gradienten verwenden die größte angeforderte Größe. Das maximale Elementvolumen und die Qualitätskriterien gelten weiterhin; verwenden Sie eine grobe Volumengrenze oder `0`, damit das Größenfeld die Auflösung steuert.

Das folgende Bild zeigt den Unterschied in der Netzauflösung bei adaptiver Vernetzung.

![Beispiel eines adaptiven Netzes](image-Adaptive_mesh-example.png)
