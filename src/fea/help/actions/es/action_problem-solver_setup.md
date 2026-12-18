# Configurar el solver matricial de los problemas

Configura los detalles del solver matricial del modelo seleccionado. Las opciones pueden variar según el **tipo de problema** aplicado.

El solver convierte un problema en un gran sistema de ecuaciones lineales que se resuelve por iteraciones. Se usan dos métodos:

- **CG** - por ejemplo calor, tensiones, electrostática y problemas de potencial.
- **GMRES** - por ejemplo flujo de fluidos y calor o partículas transportadas por un fluido. Su trabajo se divide en **Número de iteraciones internas** y **Número de iteraciones externas**. Más iteraciones internas ayudan a alcanzar la convergencia, pero requieren más memoria.

Ajustes comunes:

- **Valor de convergencia** - las iteraciones terminan cuando el error baja de este valor. Un valor menor es más preciso, pero más lento.
- **Frecuencia de salida del solver** - con qué frecuencia se muestra el progreso.

Los valores predeterminados son adecuados para la mayoría de los problemas. Si el solver no converge, compruebe la calidad de la malla y las condiciones de contorno antes de aumentar el número de iteraciones.
