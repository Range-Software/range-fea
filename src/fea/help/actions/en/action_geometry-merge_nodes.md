# Merge nodes

Merge the picked nodes into one node.

Pick nodes in the 3D area first: hold **Ctrl + Alt** (**⌘ Command + ⌥ Option** on macOS) and click them. At least two nodes of the same model must be picked. If nodes are picked in several models, they are merged in each model separately.

The resulting node is placed at the center of all merged nodes, and the elements connected to them are stretched to it. Elements whose nodes become one collapse to a simpler type, for example a triangle to a line. Such elements are moved to a separate entity named **Downgraded**.

The action is useful for closing a narrow gap or removing a tiny element by hand. To merge all nodes closer than a given distance, use **Merge near nodes**. The change can be reverted with **Undo**.
