# Generate line(s) from surface edges

Generate line entities (elements) from surface edges.

Lines are created on open edges of surfaces and on edges where neighboring elements meet at an angle of 40° or more. Edges within smoothly curved areas are skipped. The action is applied to all selected models.

New line entities use nodes of the surface, so they stay connected to it. They can be used to assign line conditions, for example to the edge of a plate. The change can be reverted with **Undo**.
