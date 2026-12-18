# Reconstruir superficie

Esta acción vuelve a triangular las superficies seleccionadas. Fusiona los elementos coplanares, elimina los nodos que no definen la forma (nodos dentro de regiones planas y en aristas rectas) y elimina los elementos diminutos y los elementos astilla.

Los nodos existentes nunca se mueven; solo la opción de malla de calidad crea nodos nuevos. Los nodos y aristas compartidos con otras entidades (puntos, líneas, superficies no seleccionadas) se conservan, las superficies cerradas siguen cerradas y no se crean nuevas autointersecciones. Solo se procesan triángulos lineales y antes hay que eliminar la malla de volumen.

* **Tolerancia angular** - ángulo máximo entre las normales de elementos coplanares y entre las direcciones de aristas colineales.
* **Tolerancia de distancia** - distancia máxima de un nodo a un plano (una recta) para considerarlo coplanar (colineal).
* **Longitud mínima de arista** - las aristas más cortas que este valor se contraen. Los detalles menores que este valor pueden desaparecer.
* **Ángulo de degeneración** - los elementos cuyo ángulo menor está por debajo de este valor se consideran astillas.
* **Triangulación de Delaunay** - termina con una triangulación de Delaunay de la superficie: las aristas cuyos ángulos opuestos suman más de 180 grados se intercambian, siempre que la forma se conserve dentro de la tolerancia de distancia.
* **Malla de calidad (insertar nodos)** - inserta nodos nuevos (refinamiento de Delaunay) de modo que el ángulo menor de los elementos sea al menos **Ángulo de calidad** y las aristas no superen **Longitud máxima de arista** (cero significa sin límite). Los nodos nuevos se colocan en la superficie existente y en las aristas vivas rectas, por lo que la forma se conserva. Las aristas compartidas con entidades no seleccionadas no se dividen. Las superficies curvas formadas por facetas inclinadas individualmente solo pueden mejorarse en parte: las facetas estrechas más largas que la longitud máxima de arista no se dividen, porque sus trozos serían astillas. Use **Remallar superficie** para ellas.

Las tolerancias predeterminadas son relativas al tamaño de las superficies seleccionadas. Las tolerancias mayores dan superficies más simplificadas.

Para situar los valores, el cuadro de diálogo muestra el tamaño de las superficies seleccionadas, el número de sus elementos y el rango y la mediana de las longitudes de sus aristas y de los ángulos menores de los elementos. Debajo de cada valor muestra, mientras se escribe, qué significa para las superficies seleccionadas: cuántos elementos vecinos se tratan como coplanares, la tolerancia de distancia en relación con el tamaño de las superficies seleccionadas, cuántas aristas se contraerán, cuántos elementos son astillas y cuántos elementos y aristas no cumplen todavía el ángulo de calidad y la longitud máxima de arista.
