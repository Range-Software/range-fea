# Corregir elementos degenerados

Detecta y corrige automáticamente los elementos degenerados.

Un elemento se considera degenerado cuando su ángulo mínimo es inferior al **Ángulo de degeneración**, o cuando algunos de sus nodos de esquina coinciden.

* **Triángulos y cuadriláteros** - el ángulo mínimo en los vértices.
* **Tetraedros** - el menor de los ángulos en los vértices de sus caras y de los ángulos diedros entre sus caras. Un tetraedro plano se detecta aunque todas sus aristas tengan longitudes similares.

Un elemento degenerado se corrige fusionando los dos nodos de su arista más corta. La fusión mueve nodos, por lo que la forma puede cambiar ligeramente.

El ángulo inicial es el valor con el que se resaltan los elementos degenerados en el modelo, definido en la *Configuración de la aplicación* como *Resaltar elementos degenerados por debajo del ángulo* (5° por defecto). Mientras se cambia el ángulo, el diálogo muestra cuántos elementos son degenerados y el ángulo mínimo y la mediana de los ángulos de los elementos del modelo.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  donde: α = ángulo mínimo
```
