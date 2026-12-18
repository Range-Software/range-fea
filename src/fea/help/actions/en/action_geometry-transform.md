# Scale, translate, rotate

Apply geometric operations on selected model geometry.


Swept, extruded, and rotational surfaces can be created if **Sweep nodes** is checked.

Values are set in the **Scale**, **Rotate** and **Translate** tabs. If they are combined, the geometry is first rotated, then scaled and finally translated. Scaling is useful for converting units, for example the scale 0.001 converts millimeters to meters.

**Apply to** selects which entities are changed: all, selected in the model tree, picked in the 3D area or visible ones. The following options are available if only a part of the model is changed:

- **Include shared nodes** - nodes shared with the rest of the model are moved too. Otherwise they stay in place.
- **Detach/split shared nodes** - the changed part is separated from the rest of the model.
- **Sweep nodes** - the gap between the original and new position is filled with new elements. **Sweep steps** is the number of their layers; rotational shapes need more steps to be smooth.

The change can be reverted with **Undo**.
