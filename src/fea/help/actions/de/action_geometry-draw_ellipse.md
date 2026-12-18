# Ellipse zeichnen

Zeichnet ein **Ellipsen**-Objekt.


Ein **Ellipsen**-Objekt ist eine Flächenentität aus N Dreieckselementen (Simplexen), wobei N der Anzahl der Winkelunterteilungen entspricht.

- **Position und Richtung des Mittelknotens** - Mittelpunkt der Ellipse und Normale ihrer Ebene.
- **Radius R1**, **Radius R2** - Längen der beiden Halbachsen. Gleiche Werte ergeben einen Kreis.
- **Startwinkel**, **Endwinkel** - Grenzen eines Ausschnitts. Die Werte 0° und 360° ergeben eine volle Ellipse.
- **Winkelunterteilungen** - Anzahl der Dreiecke. Eine höhere Zahl ergibt einen glatteren Rand.

Das Objekt wird zunächst nur vorbereitet: Es wird im 3D-Bereich angezeigt und im Bereich **Objekt zeichnen** aufgeführt, wo seine Parameter per Doppelklick geändert werden können. Vor dem Hinzufügen können mehrere Objekte vorbereitet werden. **OK** fügt alle vorbereiteten Objekte zu den ausgewählten Modellen hinzu, **Abbrechen** verwirft sie. Ist **Nahe Knoten zusammenführen** aktiviert, werden Knoten an derselben Position zusammengeführt, sodass die neuen Objekte mit der vorhandenen Geometrie verbunden sind.
