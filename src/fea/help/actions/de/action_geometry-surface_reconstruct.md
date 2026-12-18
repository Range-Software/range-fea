# Fläche rekonstruieren

Diese Aktion trianguliert die ausgewählten Flächen neu. Sie führt koplanare Elemente zusammen, entfernt Knoten, die die Form nicht bestimmen (Knoten innerhalb ebener Bereiche und auf geraden Kanten), und entfernt winzige Elemente und Splitterelemente.

Vorhandene Knoten werden nie verschoben; neue Knoten erzeugt nur die Option für das Qualitätsnetz. Mit anderen Entitäten (Punkten, Linien, nicht ausgewählten Flächen) geteilte Knoten und Kanten bleiben erhalten, geschlossene Flächen bleiben geschlossen, und es entstehen keine neuen Selbstdurchdringungen. Nur lineare Dreiecke werden verarbeitet, und das Volumennetz muss zuvor entfernt werden.

* **Winkeltoleranz** - maximaler Winkel zwischen den Normalen koplanarer Elemente und zwischen den Richtungen kollinearer Kanten.
* **Abstandstoleranz** - maximaler Abstand eines Knotens von einer Ebene (Geraden), bei dem er noch als koplanar (kollinear) gilt.
* **Minimale Kantenlänge** - kürzere Kanten als dieser Wert werden zusammengezogen. Details, die kleiner als dieser Wert sind, können verschwinden.
* **Degenerationswinkel** - Elemente, deren kleinster Winkel unter diesem Wert liegt, gelten als Splitterelemente.
* **Delaunay-Triangulation** - führt abschließend eine Delaunay-Triangulierung der Fläche aus: Kanten, deren gegenüberliegende Winkel zusammen mehr als 180 Grad ergeben, werden gekippt, sofern die Form innerhalb der Abstandstoleranz erhalten bleibt.
* **Qualitätsnetz (Knoten einfügen)** - fügt neue Knoten ein (Delaunay-Verfeinerung), sodass der kleinste Winkel der Elemente mindestens dem **Qualitätswinkel** entspricht und die Kanten nicht länger als **Maximale Kantenlänge** sind (null bedeutet keine Begrenzung). Neue Knoten werden auf der vorhandenen Fläche und auf geraden Formkanten platziert, sodass die Form erhalten bleibt. Mit nicht ausgewählten Entitäten geteilte Kanten werden nicht geteilt. Gekrümmte Flächen aus einzeln geneigten Facetten lassen sich nur teilweise verbessern: Schmale Facetten, die länger als die maximale Kantenlänge sind, werden nicht geteilt, da ihre Teile Splitterelemente wären. Verwenden Sie dafür **Fläche neu vernetzen**.

Die Standardtoleranzen sind relativ zur Größe der ausgewählten Flächen. Größere Toleranzen ergeben stärker vereinfachte Flächen.

Zur Einordnung der Werte zeigt der Dialog die Größe der ausgewählten Flächen, die Anzahl ihrer Elemente sowie Bereich und Median ihrer Kantenlängen und der kleinsten Elementwinkel. Unter jedem Wert wird während der Eingabe angezeigt, was er für die ausgewählten Flächen bedeutet: wie viele benachbarte Elemente als koplanar behandelt werden, die Abstandstoleranz im Verhältnis zur Größe der ausgewählten Flächen, wie viele Kanten zusammengezogen werden, wie viele Elemente Splitterelemente sind und wie viele Elemente und Kanten den Qualitätswinkel und die maximale Kantenlänge noch nicht einhalten.
