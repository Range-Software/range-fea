# Union

Union is a boolean operation between two intersected surfaces which will result in one surface.


All elements that are found to be inside an enclosed surface will be removed.

Any number of surfaces can be joined at once, but at least two must be selected in the model tree. The result encloses the space of all of them, and the inner walls are removed. Surface entities are kept, so different boundary conditions can still be assigned to them.

All selected surfaces must belong to one model and each of them must be closed, without holes. If a surface is not closed, use **Close hole** or **Merge near nodes** first.

Intersected elements are broken along the intersection before the unwanted ones are removed. The change can be reverted with **Undo**.
