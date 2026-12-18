# Dibujar esfera

Dibuja un objeto **esfera**.


El objeto **esfera** es una entidad de superficie formada por elementos **triángulo**.

- **Posición** - centro de la esfera.
- **Radio** - radio en metros.
- **Refinamiento** - número de pasos de refinamiento, de 1 a 5. Cada paso divide todos los triángulos en otros más pequeños: la esfera es más redonda, pero el número de elementos crece rápidamente.

El objeto contiene solo la superficie. Para rellenarlo con elementos de volumen, use **Generar malla tetraédrica**.

Primero el objeto solo se prepara: se muestra en el área 3D y en el panel **Dibujar objeto**, donde sus parámetros se cambian con doble clic. Se pueden preparar varios objetos antes de añadirlos. **Aceptar** añade todos los objetos preparados a los modelos seleccionados, **Cancelar** los descarta. Si está marcado **Fusionar nodos cercanos**, los nodos situados en la misma posición se fusionan, de modo que los objetos nuevos quedan conectados a la geometría existente.
