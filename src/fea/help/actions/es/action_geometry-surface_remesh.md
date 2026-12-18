# Remallar superficie

Esta acción sustituye los elementos de las superficies seleccionadas por otros bien formados, pequeños en las zonas curvas y grandes en las planas. Úsela antes de generar una malla de volumen cuando una superficie contenga muchos elementos astilla, normalmente tiras largas y estrechas en cilindros y redondeos de modelos importados. **Reconstruir superficie** no puede eliminarlos, porque conserva los nodos existentes y solo fusiona zonas planas.

Las aristas se dividen, contraen e intercambian, y los nodos se mueven a lo largo de la superficie original. La forma se conserva dentro de la **Desviación máxima**. Las aristas vivas, los límites entre superficies y los nodos y aristas compartidos con otras entidades (puntos, líneas, superficies no seleccionadas) se conservan, las superficies cerradas siguen cerradas y no se crean nuevas autointersecciones. Donde no se pueda lograr, se conservan los elementos originales y su número se escribe en la salida de la aplicación.

* **Longitud mínima de arista** - longitud de arista objetivo en zonas muy curvas.
* **Longitud máxima de arista** - longitud de arista objetivo en zonas planas.
* **Desviación máxima** - distancia máxima entre la superficie original y la nueva. Los valores menores dan más elementos en las zonas curvas. Debajo se muestra el valor en relación con el tamaño de las superficies seleccionadas.
* **Ángulo de arista viva** - se conservan las aristas con un ángulo mayor entre las normales de los elementos vecinos.

Las longitudes de arista son objetivos: algunas aristas son más cortas o más largas donde lo exigen las aristas vivas o la desviación máxima. Los valores predeterminados son relativos al tamaño de las superficies seleccionadas. Para obtener menos elementos, aumente la desviación máxima y la longitud mínima de arista.

Seleccione todas las superficies de un cuerpo, para que también se remallen los límites entre ellas. Las aristas compartidas con superficies no seleccionadas no se modifican, y junto a ellas pueden quedar elementos estrechos. Solo se procesan triángulos lineales y antes hay que eliminar la malla de volumen.
