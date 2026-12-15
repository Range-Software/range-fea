# Remesh surface

This action replaces the elements of the selected surfaces with well shaped ones, small in curved areas and large in flat ones. Use it before generating a volume mesh when a surface contains many sliver elements, typically long narrow strips on cylinders and fillets of imported models. **Reconstruct surface** can not remove these, because it keeps existing nodes and merges planar areas only.

Edges are split, collapsed and flipped and nodes are moved along the original surface. The shape is preserved within the **Maximum deviation**. Sharp edges, borders between surfaces and nodes and edges shared with other entities (points, lines, surfaces which are not selected) are preserved, closed surfaces stay closed and no new self-intersections are created. If this can not be achieved somewhere, the original elements are kept there and their number is written to the application output.

* **Minimum edge length** - target edge length in strongly curved areas.
* **Maximum edge length** - target edge length in flat areas.
* **Maximum deviation** - maximum distance between the original and the new surface. Smaller values give more elements in curved areas. The value relative to the size of the selected surfaces is shown below it.
* **Feature angle** - edges with a larger angle between the normals of neighboring elements are preserved.

Edge lengths are targets: some edges are shorter or longer where sharp edges or the maximum deviation require it. Default values are relative to the size of the selected surfaces. To get fewer elements, increase the maximum deviation and the minimum edge length.

Select all surfaces of a body, so that borders between them are remeshed as well. Edges shared with unselected surfaces are not changed, and narrow elements may remain next to them. Only linear triangles are processed and the volume mesh has to be removed first.
