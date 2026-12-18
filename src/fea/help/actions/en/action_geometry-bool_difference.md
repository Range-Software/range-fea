# Difference

Difference is a boolean operation between multiple intersected surfaces where one surface "carves" into another one.

Select at least two surfaces in the model tree. The dialog asks which of them should be subtracted; it is removed from all the other selected surfaces. For example, subtracting a cylinder from a block creates a hole in the block.

All selected surfaces must belong to one model and each of them must be closed, without holes. If a surface is not closed, use **Close hole** or **Merge near nodes** first.

Intersected elements are broken along the intersection before the unwanted ones are removed. The change can be reverted with **Undo**.
