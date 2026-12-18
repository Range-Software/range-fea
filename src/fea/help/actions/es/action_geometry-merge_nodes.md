# Fusionar nodos

Fusiona los nodos señalados en un solo nodo.

Señale primero los nodos en el área 3D: mantenga pulsado **Ctrl + Alt** (**⌘ Command + ⌥ Option** en macOS) y haga clic en ellos. Debe haber al menos dos nodos del mismo modelo señalados. Si hay nodos señalados en varios modelos, se fusionan en cada modelo por separado.

El nodo resultante se coloca en el centro de todos los nodos fusionados y los elementos conectados a ellos se estiran hasta él. Los elementos cuyos nodos coinciden pasan a un tipo más sencillo, por ejemplo un triángulo se convierte en una línea. Estos elementos se mueven a una entidad separada llamada **Downgraded**.

La acción es útil para cerrar a mano un hueco estrecho o eliminar un elemento diminuto. Para fusionar todos los nodos más próximos que una distancia dada, use **Fusionar nodos cercanos**. El cambio se puede revertir con **Deshacer**.
