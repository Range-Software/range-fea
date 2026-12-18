# Draw circle

Draw a **circle** object.


**Circle** object is a surface entity defined by N triangular (simplex) elements, where N equals the number of angular divisions.

- **Center node position and direction** - center of the circle and the normal of its plane.
- **Radius** - distance of the edge from the center.
- **Start angle**, **End angle** - limits of a section. Values 0° and 360° create a full circle.
- **Angular divisions** - number of triangles. A higher number gives a smoother edge.

The object is first only prepared: it is shown in the 3D area and listed in the **Draw object** panel, where its parameters can be changed by double-clicking them. More objects can be prepared before they are added. **OK** adds all prepared objects to the selected models, **Cancel** discards them. If **Merge near nodes** is checked, nodes lying at the same position are merged, so that the new objects are connected to the existing geometry.
