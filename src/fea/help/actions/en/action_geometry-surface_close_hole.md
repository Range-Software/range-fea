# Close hole

Close hole in the surface.

To close a hole its edge must be selected (picked) first.

![Surface hole](image-surface_hole.png)

To pick an edge, hold **Ctrl + Shift** (**⌘ Command + ⇧ Shift** on macOS) and click the edge of the hole. One edge is enough, the rest of the boundary is found automatically. Holes are closed one at a time.

The hole is filled with triangles which use only the existing nodes on its boundary. Flat holes give the best result; in a large curved hole the new part does not follow the curvature. Use **Remesh surface** to improve the shape of new elements.

Only a closed surface can be filled with a volume mesh. The change can be reverted with **Undo**.
