# Unión

La unión es una operación booleana entre dos superficies que se intersecan cuyo resultado es una única superficie.


Se eliminan todos los elementos que se encuentren dentro de una superficie cerrada.

Se puede unir cualquier número de superficies a la vez, pero debe haber al menos dos seleccionadas en el árbol del modelo. El resultado encierra el espacio de todas ellas y se eliminan las paredes interiores. Las entidades de superficie se conservan, por lo que se les pueden seguir asignando condiciones de contorno distintas.

Todas las superficies seleccionadas deben pertenecer a un mismo modelo y cada una debe estar cerrada, sin agujeros. Si una superficie no está cerrada, use primero **Cerrar agujero** o **Fusionar nodos cercanos**.

Los elementos intersecados se dividen primero a lo largo de la intersección y después se eliminan los sobrantes. El cambio se puede revertir con **Deshacer**.
