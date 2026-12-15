# Corregir elementos degenerados

Detecta y corrige automáticamente los elementos degenerados.

Un elemento se considera degenerado cuando su ángulo mínimo es inferior al **Ángulo de degeneración**, o cuando algunos de sus nodos de esquina coinciden.

* **Triángulos y cuadriláteros** - el ángulo mínimo en los vértices.
* **Tetraedros** - el menor de los ángulos en los vértices de sus caras y de los ángulos diedros entre sus caras. Un tetraedro plano se detecta aunque todas sus aristas tengan longitudes similares.

Un elemento degenerado se corrige volteando o colapsando sus aristas, solo si se conserva la forma de la superficie. Los elementos que no se pueden corregir así se conservan y su número se escribe en la salida de la aplicación; utilice **Remallar superficie** para eliminarlos.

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
