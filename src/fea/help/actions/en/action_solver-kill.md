# Kill solver

Immediately stop running solver.


**Warning:** Can result in corrupted data if the solver was writing to disk while being killed.

The action applies to **all** running solvers, not only to the selected model, and requires a confirmation. Results which have not been written to disk yet are lost.

Use it only if the solver does not respond to **Stop solver**. Then use **Reload results** to load results stored before the termination.
