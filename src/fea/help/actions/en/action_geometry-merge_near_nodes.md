# Merge near nodes

Merge nodes into one whose distance from each other is smaller than the specified tolerance.

Set **Tolerance** in meters. The dialog offers the smallest distance between nodes found in the model. The action is applied to all selected models.

Merging connects surfaces which only touch each other and closes narrow gaps, which is often necessary for geometry imported from STL files. **If the tolerance is too large**, small details of the model are lost. Start with a small value and increase it gradually.

The number of merged nodes is written to the application output. The change can be reverted with **Undo**.
