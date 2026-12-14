# Find sliver elements

Detect sliver elements.

An element is declared a sliver when its smallest angle is below the **Sliver angle**, or when some of its corner nodes coincide. The angle starts at the value used to highlight sliver elements in the model, set in *Application settings* as *Highlight sliver elements below angle* (default 5°). While the angle is being changed, the dialog shows how many elements are slivers and the smallest and median element angle in the model.

* **Triangles and quadrilaterals** - the smallest corner angle.
* **Tetrahedra** - the smallest of the corner angles of their faces and of the dihedral angles between their faces. A flat tetrahedron is found even when all its edges have similar lengths.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  where: α = smallest angle
```
