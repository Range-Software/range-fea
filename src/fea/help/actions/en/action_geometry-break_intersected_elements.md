# Break intersected elements

Detect and break (repair) intersected surface elements.

Elements which cross each other are split along their intersection, so that the surfaces share nodes and edges there. A volume mesh can not be generated correctly on a surface with intersected elements.

**Number of iterations** limits how many times the search is repeated, as splitting may reveal further intersections. The default value is 3. If some intersections remain, run the action again with a higher value. Use **Find intersected elements** to check the result.

Splitting may create small or narrow elements. Use **Remesh surface** to improve them. The change can be reverted with **Undo**.
