# Dibujar hexaedro

Dibuja un objeto **hexaedro**.


El objeto **hexaedro** es una entidad de superficie formada por al menos 6 elementos **cuadrilátero**.


El número de elementos se define mediante el número de divisiones axiales.

- **Posición** - posición del bloque en el espacio.
- **Tamaño X**, **Tamaño Y**, **Tamaño Z** - dimensiones en metros. Valores iguales crean un cubo.
- **Divisiones X**, **Divisiones Y**, **Divisiones Z** - número de elementos a lo largo de cada arista.

El objeto contiene solo la superficie. Para rellenarlo con elementos de volumen, use **Generar malla tetraédrica**.

Primero el objeto solo se prepara: se muestra en el área 3D y en el panel **Dibujar objeto**, donde sus parámetros se cambian con doble clic. Se pueden preparar varios objetos antes de añadirlos. **Aceptar** añade todos los objetos preparados a los modelos seleccionados, **Cancelar** los descarta. Si está marcado **Fusionar nodos cercanos**, los nodos situados en la misma posición se fusionan, de modo que los objetos nuevos quedan conectados a la geometría existente.
