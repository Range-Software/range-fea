# Draw hexahedron

Draw a **hexahedron** object.


**Hexahedron** object is a surface entity made of at least 6 **quadrilateral** elements.


Number of elements is defined by number of axial divisions.

- **Position** - position of the block in space.
- **X size**, **Y size**, **Z size** - dimensions in meters. Equal values create a cube.
- **X divisions**, **Y divisions**, **Z divisions** - number of elements along each edge.

The object contains only the surface. To fill it with volume elements, use **Generate tetrahedral mesh**.

The object is first only prepared: it is shown in the 3D area and listed in the **Draw object** panel, where its parameters can be changed by double-clicking them. More objects can be prepared before they are added. **OK** adds all prepared objects to the selected models, **Cancel** discards them. If **Merge near nodes** is checked, nodes lying at the same position are merged, so that the new objects are connected to the existing geometry.
