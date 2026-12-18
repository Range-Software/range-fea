# Fusionar nodos cercanos

Fusiona en uno solo los nodos cuya distancia entre sí sea menor que la tolerancia especificada.

Defina la **Tolerancia** en metros. El cuadro de diálogo propone la menor distancia entre nodos encontrada en el modelo. La acción se aplica a todos los modelos seleccionados.

La fusión conecta superficies que solo se tocan y cierra huecos estrechos, lo que suele ser necesario en geometría importada de archivos STL. **Si la tolerancia es demasiado grande**, se pierden los detalles pequeños del modelo. Empiece con un valor pequeño y auméntelo poco a poco.

El número de nodos fusionados se escribe en la salida de la aplicación. El cambio se puede revertir con **Deshacer**.
