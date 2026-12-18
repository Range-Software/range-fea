# Draw cylinder

Draw a **cylinder** object.


**Cylinder** object is a surface entity made of **triangle** elements.


**Cone** can be created by setting either top or bottom radius to **0**.

- **Position (bottom)**, **Position (top)** - centers of both bases. They define the axis and the height of the cylinder.
- **Radius (bottom)**, **Radius (top)** - radii of both bases.
- **Start angle**, **End angle** - limits of a section. Values 0° and 360° create a full cylinder.
- **Angular divisions** - number of divisions around the axis. A higher number gives a rounder shape.
- **Axial divisions** - number of divisions along the axis.

The object is first only prepared: it is shown in the 3D area and listed in the **Draw object** panel, where its parameters can be changed by double-clicking them. More objects can be prepared before they are added. **OK** adds all prepared objects to the selected models, **Cancel** discards them. If **Merge near nodes** is checked, nodes lying at the same position are merged, so that the new objects are connected to the existing geometry.
