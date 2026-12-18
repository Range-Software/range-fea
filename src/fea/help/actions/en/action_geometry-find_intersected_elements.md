# Find intersected elements

Detect intersected surface elements. Intersected surface elements will be highlighted.

Elements intersect when they pass through each other without sharing nodes, typically where imported or drawn bodies overlap. Such surfaces are not suitable for generating a volume mesh. The action is applied to all selected models.

The action only marks the elements, the geometry is not changed. Use **Break intersected elements** to repair them, or boolean operations to join whole bodies.
