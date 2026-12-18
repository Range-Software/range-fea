# Generar línea(s) a partir de los bordes de la superficie

Genera entidades de línea (elementos) a partir de los bordes de la superficie.

Las líneas se crean en las aristas abiertas de las superficies y en las aristas donde los elementos vecinos se encuentran con un ángulo de 40° o mayor. Se omiten las aristas de zonas con curvatura suave. La acción se aplica a todos los modelos seleccionados.

Las nuevas entidades de línea usan nodos de la superficie, por lo que siguen conectadas a ella. Permiten asignar condiciones de línea, por ejemplo en el borde de una placa. El cambio se puede revertir con **Deshacer**.
