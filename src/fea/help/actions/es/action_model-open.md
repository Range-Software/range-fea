# Abrir modelo
Abre un modelo guardado previamente.

Además de los archivos de modelo de Range, se puede abrir geometría en formatos RAW, STL y STEP (*.step, *.stp). Los sólidos y láminas de los archivos STEP se triangulan, cada cuerpo se convierte en una superficie independiente y las coordenadas se convierten a metros.

Si la sesión ya contiene modelos, el programa pregunta si se deben sustituir por el modelo abierto (**Reemplazar**) o si este se debe añadir a ellos (**Añadir**). Los modelos reemplazados se cierran y sus cambios no guardados se pierden, pero solo después de que el nuevo modelo se haya cargado correctamente. Los modelos no se pueden reemplazar mientras el solver está en ejecución. Si el archivo se creó con una versión más reciente del programa, se pide confirmación, ya que algunos datos podrían no leerse correctamente.

Después de abrir geometría importada se recomienda comprobarla con **Buscar elementos intersecados** y **Buscar elementos degenerados**. Los archivos RAW y STL no contienen unidades y sus coordenadas se interpretan como metros; use **Escalar, trasladar, rotar** para convertirlas.
