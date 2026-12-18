# Reload Results

Reload results from model file for selected model.


This action is useful when waiting for a long running simulation such as CFD and visualization of temporary results is needed.

The whole model is read again from its file, so changes which have not been saved are replaced by the content of the file. The change can be reverted with **Undo**.

When the solver finishes, its results are loaded automatically and this action is not needed.
