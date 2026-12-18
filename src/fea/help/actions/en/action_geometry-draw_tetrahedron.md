# Draw tetrahedron

Draw a **tetrahedron** object.


**Tetrahedron** object is a volume entity with one tetrahedron (simplex) element that consists of four nodes and has four triangular sides.

The parameters are positions of the four nodes in meters. The nodes must not lie in one plane, otherwise the element has no volume. Unlike other drawn bodies, the tetrahedron is a volume entity and does not need a mesh to be generated.

The object is first only prepared: it is shown in the 3D area and listed in the **Draw object** panel, where its parameters can be changed by double-clicking them. More objects can be prepared before they are added. **OK** adds all prepared objects to the selected models, **Cancel** discards them. If **Merge near nodes** is checked, nodes lying at the same position are merged, so that the new objects are connected to the existing geometry.
