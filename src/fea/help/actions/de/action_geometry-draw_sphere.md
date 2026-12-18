# Kugel zeichnen

Zeichnet ein **Kugel**-Objekt.


Ein **Kugel**-Objekt ist eine Flächenentität aus **Dreieckselementen**.

- **Position** - Mittelpunkt der Kugel.
- **Radius** - Radius in Metern.
- **Verfeinerung** - Anzahl der Verfeinerungsschritte von 1 bis 5. Jeder Schritt teilt alle Dreiecke in kleinere, sodass die Kugel runder wird, die Anzahl der Elemente aber schnell wächst.

Das Objekt enthält nur die Oberfläche. Um es mit Volumenelementen zu füllen, verwenden Sie **Tetraedernetz erzeugen**.

Das Objekt wird zunächst nur vorbereitet: Es wird im 3D-Bereich angezeigt und im Bereich **Objekt zeichnen** aufgeführt, wo seine Parameter per Doppelklick geändert werden können. Vor dem Hinzufügen können mehrere Objekte vorbereitet werden. **OK** fügt alle vorbereiteten Objekte zu den ausgewählten Modellen hinzu, **Abbrechen** verwirft sie. Ist **Nahe Knoten zusammenführen** aktiviert, werden Knoten an derselben Position zusammengeführt, sodass die neuen Objekte mit der vorhandenen Geometrie verbunden sind.
