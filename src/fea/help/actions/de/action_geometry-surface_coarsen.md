# Fläche vergröbern

Diese Aktion vereinfacht die ausgewählten Flächen durch Entfernen kleiner Elemente. Ein Element, dessen kürzeste Kante kürzer als **Kantenlänge** oder dessen Fläche kleiner als **Elementfläche** ist, wird durch Zusammenführen der beiden Knoten seiner kürzesten Kante entfernt. Dies wird wiederholt, bis kein solches Element mehr entfernt werden kann.

Die Form der Fläche kann sich um die Hälfte von **Kantenlänge** ändern (oder der Kante eines gleichseitigen Dreiecks mit der **Elementfläche**, falls diese länger ist). Elemente bleiben erhalten, wenn ihre Entfernung die Form stärker verändern, die Fläche falten oder aufreißen würde; ihre Anzahl wird in die Anwendungsausgabe geschrieben. Um eine Fläche ohne Formänderung zu vereinfachen, verwenden Sie **Fläche rekonstruieren**. Um schlecht geformte Elemente zu ersetzen, verwenden Sie **Fläche neu vernetzen**.

* **Kantenlänge** - Elemente, deren kürzeste Kante kürzer als dieser Wert ist, werden entfernt.
* **Elementfläche** - Elemente mit einer kleineren Fläche als diesem Wert werden entfernt.

Zur Einordnung der Werte zeigt der Dialog die Größe der ausgewählten Flächen, die Anzahl ihrer Elemente sowie Bereich und Median der kürzesten Elementkanten und der Elementflächen. Unter jedem Wert wird während der Eingabe angezeigt, wie viele Elemente darunter liegen, und bei der Fläche auch die Kante eines gleichseitigen Dreiecks mit dieser Fläche. Auch die Anzahl der im ersten Durchlauf entfernten Elemente wird angezeigt; in späteren Durchläufen können weitere entfernt werden, da zusammengeführte Knoten ihre Nachbarn verändern, und einige Elemente können erhalten bleiben.
