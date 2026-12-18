# Skalieren, verschieben, drehen

Wendet geometrische Operationen auf die ausgewählte Modellgeometrie an.


Wenn **Knoten extrudieren** aktiviert ist, können gezogene, extrudierte und Rotationsflächen erstellt werden.

Die Werte werden in den Registerkarten **Maßstab**, **Drehen** und **Verschieben** festgelegt. Werden sie kombiniert, wird die Geometrie zuerst gedreht, dann skaliert und zuletzt verschoben. Skalieren ist zum Umrechnen von Einheiten nützlich, zum Beispiel rechnet der Maßstab 0,001 Millimeter in Meter um.

**Anwenden auf** bestimmt, welche Entitäten geändert werden: alle, im Modellbaum ausgewählte, im 3D-Bereich angewählte oder sichtbare. Wird nur ein Teil des Modells geändert, stehen folgende Optionen zur Verfügung:

- **Gemeinsame Knoten einbeziehen** - Knoten, die mit dem Rest des Modells geteilt werden, werden mitbewegt. Andernfalls bleiben sie an ihrem Platz.
- **Gemeinsame Knoten lösen/trennen** - der geänderte Teil wird vom Rest des Modells getrennt.
- **Knoten extrudieren** - der Zwischenraum zwischen ursprünglicher und neuer Position wird mit neuen Elementen gefüllt. **Extrusionsschritte** ist die Anzahl ihrer Schichten; Rotationsformen brauchen mehr Schritte, um glatt zu sein.

Die Änderung kann mit **Rückgängig** zurückgenommen werden.
