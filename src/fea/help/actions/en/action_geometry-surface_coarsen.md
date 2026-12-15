# Coarsen surface

This action simplifies the selected surfaces by removing small elements. An element whose shortest edge is shorter than **Edge length**, or whose area is smaller than **Element area**, is removed by merging the two nodes of its shortest edge. This is repeated until no such element can be removed.

The shape of the surface may change by a half of the **Edge length** (or of the edge of an equilateral triangle with the **Element area**, if it is longer). Elements are kept if removing them would change the shape more, fold the surface or tear it; their number is written to the application output. To simplify a surface without changing its shape, use **Reconstruct surface**. To replace badly shaped elements, use **Remesh surface**.

* **Edge length** - elements with the shortest edge shorter than this value are removed.
* **Element area** - elements with an area smaller than this value are removed.

To put the values into perspective, the dialog shows the size of the selected surfaces, the number of their elements, and the range and median of their shortest element edges and element areas. Below each value it shows, while typing, how many elements are below it, and for the area also the edge of an equilateral triangle with that area. The number of elements removed in the first pass is shown as well; more elements may be removed in later passes, as merged nodes change their neighbors, and some elements may be kept.
