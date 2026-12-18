# Tetraeder zeichnen

Zeichnet ein **Tetraeder**-Objekt.


Ein **Tetraeder**-Objekt ist eine Volumenentität mit einem Tetraederelement (Simplex), das aus vier Knoten besteht und vier dreieckige Seiten hat.

Die Parameter sind die Positionen der vier Knoten in Metern. Die Knoten dürfen nicht in einer Ebene liegen, sonst hat das Element kein Volumen. Anders als die übrigen gezeichneten Körper ist der Tetraeder eine Volumen-Entität, für die kein Netz erzeugt werden muss.

Das Objekt wird zunächst nur vorbereitet: Es wird im 3D-Bereich angezeigt und im Bereich **Objekt zeichnen** aufgeführt, wo seine Parameter per Doppelklick geändert werden können. Vor dem Hinzufügen können mehrere Objekte vorbereitet werden. **OK** fügt alle vorbereiteten Objekte zu den ausgewählten Modellen hinzu, **Abbrechen** verwirft sie. Ist **Nahe Knoten zusammenführen** aktiviert, werden Knoten an derselben Position zusammengeführt, sodass die neuen Objekte mit der vorhandenen Geometrie verbunden sind.
