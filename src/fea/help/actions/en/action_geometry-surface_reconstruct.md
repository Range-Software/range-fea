# Reconstruct surface

This action retriangulates the selected surfaces. It merges coplanar elements, removes nodes which do not define the shape (nodes inside planar regions and on straight edges) and removes tiny and sliver elements.

Existing nodes are never moved, new nodes are created only by the quality mesh option. Nodes and edges shared with other entities (points, lines, surfaces which are not selected) are preserved, closed surfaces stay closed and no new self-intersections are created. Only linear triangles are processed and the volume mesh has to be removed first.

* **Angle tolerance** - maximum angle between normals of coplanar elements and between directions of collinear edges.
* **Distance tolerance** - maximum distance of a node from a plane (line) to be considered coplanar (collinear).
* **Minimum edge length** - edges shorter than this value are collapsed. Features smaller than this value may be removed.
* **Sliver angle** - elements with the smallest angle below this value are considered slivers.
* **Delaunay triangulation** - finish with Delaunay triangulation of the surface: edges whose opposite angles sum to more than 180 degrees are flipped, provided the shape is preserved within the distance tolerance.
* **Quality mesh (insert nodes)** - insert new nodes (Delaunay refinement) so that elements have the smallest angle of at least the **Quality angle** and edges are not longer than the **Maximum edge length** (zero means no limit). New nodes are placed on the existing surface and on straight feature edges, so the shape is preserved. Edges shared with unselected entities are not split. Curved surfaces made of individually tilted facets can be improved only partially: narrow facets longer than the maximum edge length are not split, because their pieces would be slivers. Use **Remesh surface** for them.

Default tolerances are relative to the size of the selected surfaces. Larger tolerances result in more simplified surfaces.

To put the values into perspective, the dialog shows the size of the selected surfaces, the number of their elements, the range and median of their edge lengths and of the smallest element angles. Below each value it shows, while typing, what the value means for the selected surfaces: how many neighboring elements are treated as coplanar, the distance tolerance relative to the size of the selected surfaces, how many edges will be collapsed, how many elements are slivers, and how many elements and edges do not yet meet the quality angle and the maximum edge length.
