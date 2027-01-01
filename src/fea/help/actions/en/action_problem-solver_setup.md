# Setup Problem(s) matrix solver

Configure matrix solver details for selected model. Options can differ based on applied **Problem type**.

The solver turns a problem into a large system of linear equations, which is solved in iterations. Two methods are used:

- **CG** - for example heat, stress, electrostatics and potential problems.
- **GMRES** - for example fluid flow, heat radiation, and heat or particles carried by a fluid. Its work is divided into **Number of inner iterations** and **Number of outer iterations**. More inner iterations help to reach convergence, but need more memory. The default is 200 inner iterations. Their number is reduced, and the log says so, when they would take more than a quarter of the computer memory. Models saved by earlier versions keep their number, usually 10, which is often too low.

Common settings:

- **Convergence value** - iterations end when the error drops below this value. The error is what remains of the equations, relative to their right-hand side (loads, sources and prescribed values). A smaller value is more accurate, but slower.
- **Solver output frequency** - how often the progress is written out.

Default values are suitable for most problems. If the solver does not converge, check the mesh quality and boundary conditions before increasing the number of iterations.

The solver log shows a warning when the iterations end with an error above the convergence value. The result can then be inaccurate. In a task group with more iterations, warnings of the first ones do no harm if the last ones have none.
