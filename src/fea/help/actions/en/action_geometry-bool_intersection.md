# Intersection

Intersection is a boolean operation between multiple intersected surfaces where only elements that are enclosed within all surfaces are kept.

Select at least two surfaces in the model tree. The result encloses only the space which is common to all of them. For example, the intersection of two overlapping spheres has the shape of a lens. If the surfaces do not overlap, nothing remains.

All selected surfaces must belong to one model and each of them must be closed, without holes. If a surface is not closed, use **Close hole** or **Merge near nodes** first.

Intersected elements are broken along the intersection before the unwanted ones are removed. The change can be reverted with **Undo**.
