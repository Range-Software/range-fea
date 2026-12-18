# Simplificar superficie

Esta acción simplifica las superficies seleccionadas eliminando los elementos pequeños. Un elemento cuya arista más corta es menor que **Longitud de arista**, o cuya área es menor que **Área del elemento**, se elimina fusionando los dos nodos de su arista más corta. Esto se repite hasta que no se pueda eliminar ningún elemento más de ese tipo.

La forma de la superficie puede cambiar en la mitad de **Longitud de arista** (o de la arista de un triángulo equilátero con el **Área del elemento**, si es más larga). Los elementos se conservan si al eliminarlos la forma cambiara más, la superficie se plegara o se rasgara; su número se escribe en la salida de la aplicación. Para simplificar una superficie sin cambiar su forma, use **Reconstruir superficie**. Para sustituir elementos mal formados, use **Remallar superficie**.

* **Longitud de arista** - se eliminan los elementos cuya arista más corta es menor que este valor.
* **Área del elemento** - se eliminan los elementos con un área menor que este valor.

Para situar los valores, el cuadro de diálogo muestra el tamaño de las superficies seleccionadas, el número de sus elementos y el rango y la mediana de las aristas más cortas y de las áreas de los elementos. Debajo de cada valor muestra, mientras se escribe, cuántos elementos están por debajo de él y, para el área, también la arista de un triángulo equilátero con esa área. También se muestra el número de elementos eliminados en la primera pasada; en pasadas posteriores pueden eliminarse más, ya que los nodos fusionados modifican su entorno, y algunos elementos pueden conservarse.
