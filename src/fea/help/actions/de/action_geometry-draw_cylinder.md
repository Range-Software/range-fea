# Zylinder zeichnen

Zeichnet ein **Zylinder**-Objekt.


Ein **Zylinder**-Objekt ist eine Flächenentität aus **Dreieckselementen**.


Ein **Kegel** entsteht, wenn der obere oder untere Radius auf **0** gesetzt wird.

- **Position (unten)**, **Position (oben)** - Mittelpunkte der beiden Grundflächen. Sie bestimmen Achse und Höhe des Zylinders.
- **Radius (unten)**, **Radius (oben)** - Radien der beiden Grundflächen.
- **Startwinkel**, **Endwinkel** - Grenzen eines Ausschnitts. Die Werte 0° und 360° ergeben einen vollen Zylinder.
- **Winkelunterteilungen** - Anzahl der Unterteilungen um die Achse. Eine höhere Zahl ergibt eine rundere Form.
- **Axiale Unterteilungen** - Anzahl der Unterteilungen entlang der Achse.

Das Objekt wird zunächst nur vorbereitet: Es wird im 3D-Bereich angezeigt und im Bereich **Objekt zeichnen** aufgeführt, wo seine Parameter per Doppelklick geändert werden können. Vor dem Hinzufügen können mehrere Objekte vorbereitet werden. **OK** fügt alle vorbereiteten Objekte zu den ausgewählten Modellen hinzu, **Abbrechen** verwirft sie. Ist **Nahe Knoten zusammenführen** aktiviert, werden Knoten an derselben Position zusammengeführt, sodass die neuen Objekte mit der vorhandenen Geometrie verbunden sind.
