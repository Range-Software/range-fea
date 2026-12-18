# Quader zeichnen

Zeichnet ein **Quader**-Objekt.


Ein **Quader**-Objekt ist eine Flächenentität aus mindestens 6 **Viereckselementen**.


Die Anzahl der Elemente wird durch die Anzahl der axialen Unterteilungen bestimmt.

- **Position** - Lage des Quaders im Raum.
- **Größe X**, **Größe Y**, **Größe Z** - Abmessungen in Metern. Gleiche Werte ergeben einen Würfel.
- **Unterteilungen X**, **Unterteilungen Y**, **Unterteilungen Z** - Anzahl der Elemente entlang jeder Kante.

Das Objekt enthält nur die Oberfläche. Um es mit Volumenelementen zu füllen, verwenden Sie **Tetraedernetz erzeugen**.

Das Objekt wird zunächst nur vorbereitet: Es wird im 3D-Bereich angezeigt und im Bereich **Objekt zeichnen** aufgeführt, wo seine Parameter per Doppelklick geändert werden können. Vor dem Hinzufügen können mehrere Objekte vorbereitet werden. **OK** fügt alle vorbereiteten Objekte zu den ausgewählten Modellen hinzu, **Abbrechen** verwirft sie. Ist **Nahe Knoten zusammenführen** aktiviert, werden Knoten an derselben Position zusammengeführt, sodass die neuen Objekte mit der vorhandenen Geometrie verbunden sind.
