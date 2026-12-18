# Abrir modelo
Abre un modelo guardado previamente.

Además de los archivos de modelo de Range, se puede abrir geometría en formatos RAW, STL y STEP (*.step, *.stp). Los sólidos y láminas de los archivos STEP se triangulan, cada cuerpo se convierte en una superficie independiente y las coordenadas se convierten a metros.

El modelo abierto se añade a la sesión actual y los modelos ya abiertos siguen abiertos. Si el archivo se creó con una versión más reciente del programa, se pide confirmación, ya que algunos datos podrían no leerse correctamente.

Después de abrir geometría importada se recomienda comprobarla con **Buscar elementos intersecados** y **Buscar elementos degenerados**. Los archivos RAW y STL no contienen unidades y sus coordenadas se interpretan como metros; use **Escalar, trasladar, rotar** para convertirlas.
