# Setup Problem(s) matrix solver

Configure matrix solver details for selected model. Options can differ based on applied **Problem type**.

The solver turns a problem into a large system of linear equations, which is solved in iterations. Two methods are used:

- **CG** - for example heat, stress, electrostatics and potential problems.
- **GMRES** - for example fluid flow and heat or particles carried by a fluid. Its work is divided into **Number of inner iterations** and **Number of outer iterations**. More inner iterations help to reach convergence, but need more memory.

Common settings:

- **Convergence value** - iterations end when the error drops below this value. A smaller value is more accurate, but slower.
- **Solver output frequency** - how often the progress is written out.

Default values are suitable for most problems. If the solver does not converge, check the mesh quality and boundary conditions before increasing the number of iterations.
