# Undo

Undo last model action.

The tool tip of the action shows what will be reverted. Besides geometry, changes of the problem setup and results, such as **Drop results**, can be reverted too. If more models are selected, the last action of each of them is reverted.

The number of steps which can be reverted is limited by **Number of history (undo) records** in **Application settings**. The default value is 3. A higher number needs more memory, as each record contains a copy of the model. Use **Redo** to return the reverted change.
