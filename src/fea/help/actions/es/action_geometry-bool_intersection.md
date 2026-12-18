# Intersección

La intersección es una operación booleana entre varias superficies que se intersecan, en la que solo se conservan los elementos encerrados por todas las superficies.

Seleccione al menos dos superficies en el árbol del modelo. El resultado encierra solo el espacio común a todas ellas. Por ejemplo, la intersección de dos esferas superpuestas tiene forma de lente. Si las superficies no se superponen, no queda nada.

Todas las superficies seleccionadas deben pertenecer a un mismo modelo y cada una debe estar cerrada, sin agujeros. Si una superficie no está cerrada, use primero **Cerrar agujero** o **Fusionar nodos cercanos**.

Los elementos intersecados se dividen primero a lo largo de la intersección y después se eliminan los sobrantes. El cambio se puede revertir con **Deshacer**.
