# Merge selected entities

Merge two selected entities of same type into one entity.


This action is opposite of **Marking** action.

Select at least two entities of the same type (points, lines, surfaces or volumes) in the model tree. More types can be selected at once; each type is merged separately. A dialog lists the entities before they are merged.

The resulting entity keeps the name, material and conditions of the first one, those of the other entities are lost. Elements and nodes are not changed, so the shape stays the same. Entities do not have to touch each other. The change can be reverted with **Undo**.
