# Define monitoring points

**Monitoring points** are defined by X Y and Z coordinates and can be assigned any **Variable** for given **Problem type**. For example in **Transient heat-transfer** a variable **Temperature** can be assigned to **monitoring point** to see progress at given point in space.

Click **Add** to create a row, choose a variable and enter coordinates in meters. **Set coordinates from picked element/node** takes the position from the 3D area, so that coordinates do not have to be typed. The offered variables depend on the selected problem, therefore use **Select problem** first.

Points must be defined before the solver is started and should lie inside the model. Values are displayed by **Monitoring points** in the **Report** menu. They are also a good way to see whether a calculation has settled down.
