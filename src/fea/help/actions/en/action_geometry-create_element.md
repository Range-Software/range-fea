# Create element

Create an element from selected (picked) nodes.

- 1 node `->` Point element
- 2 nodes `->` Line (segment) element
- 3 nodes `->` Triangle element
- 4 nodes `->` Quadrilateral or Tetrahedral element (program will ask)

Pick nodes in the 3D area first: hold **Ctrl + Alt** (**⌘ Command + ⌥ Option** on macOS) and click them. All nodes must belong to the same model and not more than four can be picked. Picks are cleared once the element is created.

The action is useful for repairing a surface manually, for example for filling a missing triangle, or for adding a line element between two existing nodes. The change can be reverted with **Undo**.
