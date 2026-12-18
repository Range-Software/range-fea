# Start solver

Start **solver task** in the background for selected model.


**Solver task** will execute all **Problem tasks** as defined in **Select problem**.

A model which has not been saved yet must be saved first. The setup is then checked and the dialog lists:

- **Errors** - they must be corrected before the solver can start, for example no selected problem, a missing material or boundary condition.
- **Warnings** - the solver can be started, but the setup should be checked.

If the model already contains results, check **Restart solver / continue** to continue from them instead of starting from the beginning.

Progress is displayed in **Process output** and you can continue working in the meantime. When the solver finishes, results are loaded into the model automatically.
