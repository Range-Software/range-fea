# Remallar superficie

Esta acción sustituye los elementos de las superficies seleccionadas por otros bien formados, pequeños en zonas curvas y grandes en zonas planas. Utilícela antes de generar una malla de volumen cuando una superficie contenga muchos elementos degenerados, normalmente tiras largas y estrechas en cilindros y redondeos de modelos importados.

La forma se conserva dentro de la **Desviación máxima**. Se conservan las aristas vivas, los bordes de las superficies y los nodos y aristas compartidos con otras entidades, y las superficies cerradas siguen cerradas. Solo se procesan triángulos lineales y antes hay que eliminar la malla de volumen.

* **Longitud mínima de arista** - longitud de arista objetivo en zonas muy curvas.
* **Longitud máxima de arista** - longitud de arista objetivo en zonas planas.
* **Desviación máxima** - distancia máxima entre la superficie original y la nueva. Los valores menores dan más elementos en zonas curvas.
* **Ángulo de arista viva** - se conservan las aristas con un ángulo mayor entre las normales de los elementos vecinos.

Seleccione todas las superficies de un cuerpo para que también se remallen los bordes entre ellas.
