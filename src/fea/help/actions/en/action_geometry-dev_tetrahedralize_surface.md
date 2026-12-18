# Tetrahedralize surface

Fill the space enclosed by the selected surfaces with tetrahedra. Nodes are added inside only where they are necessary, so the elements are large and often badly shaped. The selected surfaces must together form a closed surface.

**Warning:** existing volume elements of the model are removed first.

The result is not suitable for a calculation. To create a mesh for the solver, use **Generate tetrahedral mesh**. The change can be reverted with **Undo**.
