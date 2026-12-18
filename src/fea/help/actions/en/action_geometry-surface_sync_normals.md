# Synchronize normals

This action will travel through all neighboring (connected) surface elements and will synchronize their normals so that they point in the "similar" direction.

All surfaces of the selected models are processed, no entities have to be selected. On closed bodies the normals are turned outwards.

Inconsistent normals are common in imported geometry and can be recognized by silver spots on the surface, as the back side of elements is displayed in silver. They may lead, for example, to a wrong direction of pressure. The change can be reverted with **Undo**.
