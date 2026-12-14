# Coarsen surface

This action simplifies the selected surfaces by removing small elements. An element whose shortest edge is shorter than **Edge length**, or whose area is smaller than **Element area**, is removed by merging the two nodes of its shortest edge. This is repeated until no such element remains.

Merging moves nodes, so the shape of the surface may change. To simplify a surface without changing its shape, use **Reconstruct surface**.

* **Edge length** - elements with the shortest edge shorter than this value are removed.
* **Element area** - elements with an area smaller than this value are removed.

To put the values into perspective, the dialog shows the size of the selected surfaces, the number of their elements, and the range and median of their shortest element edges and element areas. Below each value it shows, while typing, how many elements are below it, and for the area also the edge of an equilateral triangle with that area. The number of elements removed in the first pass is shown as well; more elements may be removed in later passes, as merged nodes change their neighbors.
