# Draw sphere

Draw a **sphere** object.


**Sphere** object is a surface entity made of **triangle** elements.

- **Position** - center of the sphere.
- **Radius** - radius in meters.
- **Refinement** - number of refinement steps from 1 to 5. Each step divides every triangle into smaller ones, so the sphere gets rounder, but the number of elements grows quickly.

The object contains only the surface. To fill it with volume elements, use **Generate tetrahedral mesh**.

The object is first only prepared: it is shown in the 3D area and listed in the **Draw object** panel, where its parameters can be changed by double-clicking them. More objects can be prepared before they are added. **OK** adds all prepared objects to the selected models, **Cancel** discards them. If **Merge near nodes** is checked, nodes lying at the same position are merged, so that the new objects are connected to the existing geometry.
