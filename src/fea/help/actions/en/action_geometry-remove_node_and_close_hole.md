# Remove node and close hole

Remove selected (picked) node and close hole with new elements if possible.

Pick nodes in the 3D area first: hold **Ctrl + Alt** (**⌘ Command + ⌥ Option** on macOS) and click them. More nodes can be removed at once. The program asks for a confirmation.

Elements connected to the node are removed and the hole is filled with new triangles which use only the surrounding nodes. The action is suitable for removing unwanted spikes or too dense nodes. The shape changes slightly if the node did not lie in a flat area. The change can be reverted with **Undo**.
