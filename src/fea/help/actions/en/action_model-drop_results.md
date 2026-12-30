# Drop Results

Drop results and/or delete records (model files) for selected model.

- **Clear results from current model** - removes results from the model in memory. Geometry and problem setup are kept. This can be reverted with **Undo**.
- **Delete all records (model files) related to this model** - deletes files with results of individual time steps or modes from the disk. The files are listed in the dialog. **They can not be restored.** The model file itself stays on the disk with the last stored results, until the model is saved again.

Use the action before a new calculation which should not continue from old results, or to free disk space after a long transient simulation. The action is applied to all selected models.
