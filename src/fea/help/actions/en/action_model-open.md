# Open Model
Open previously saved model.

Besides Range model files, geometry in RAW, STL and STEP (*.step, *.stp) formats can be opened. Solids and shells from STEP files are triangulated, each body becomes a separate surface and coordinates are converted to meters.

If the session already contains models, the program asks whether to **Replace** them with the opened model or **Add** it to them. Replaced models are closed and their unsaved changes are lost, but only after the new model has been loaded successfully. Models can not be replaced while the solver is running. If the file was created by a newer version of the program, a confirmation is required, as some data may not be read correctly.

After opening imported geometry it is recommended to check it with **Find intersected elements** and **Find sliver elements**. RAW and STL files contain no units and their coordinates are taken as meters; use **Scale, translate, rotate** to convert them.
