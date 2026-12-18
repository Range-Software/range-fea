# Dibujar elipse

Dibuja un objeto **elipse**.


El objeto **elipse** es una entidad de superficie definida por N elementos triangulares (símplex), donde N es igual al número de divisiones angulares.

- **Posición y dirección del nodo central** - centro de la elipse y normal de su plano.
- **Radio R1**, **Radio R2** - longitudes de los dos semiejes. Valores iguales crean un círculo.
- **Ángulo inicial**, **Ángulo final** - límites de un sector. Los valores 0° y 360° crean una elipse completa.
- **Divisiones angulares** - número de triángulos. Un número mayor da un borde más suave.

Primero el objeto solo se prepara: se muestra en el área 3D y en el panel **Dibujar objeto**, donde sus parámetros se cambian con doble clic. Se pueden preparar varios objetos antes de añadirlos. **Aceptar** añade todos los objetos preparados a los modelos seleccionados, **Cancelar** los descarta. Si está marcado **Fusionar nodos cercanos**, los nodos situados en la misma posición se fusionan, de modo que los objetos nuevos quedan conectados a la geometría existente.
