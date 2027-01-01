# Configurar el solver matricial de los problemas

Configura los detalles del solver matricial del modelo seleccionado. Las opciones pueden variar según el **tipo de problema** aplicado.

El solver convierte un problema en un gran sistema de ecuaciones lineales que se resuelve por iteraciones. Se usan dos métodos:

- **CG** - por ejemplo calor, tensiones, electrostática y problemas de potencial.
- **GMRES** - por ejemplo flujo de fluidos, radiación térmica, y calor o partículas transportadas por un fluido. Su trabajo se divide en **Número de iteraciones internas** y **Número de iteraciones externas**. Más iteraciones internas ayudan a alcanzar la convergencia, pero requieren más memoria. El valor predeterminado es de 200 iteraciones internas. Su número se reduce, y el registro lo indica, cuando ocuparían más de una cuarta parte de la memoria del ordenador. Los modelos guardados con versiones anteriores conservan su número, normalmente 10, que a menudo es insuficiente.

Ajustes comunes:

- **Valor de convergencia** - las iteraciones terminan cuando el error baja de este valor. El error es el resto de las ecuaciones respecto a su lado derecho (cargas, fuentes y valores prescritos). Un valor menor es más preciso, pero más lento.
- **Frecuencia de salida del solver** - con qué frecuencia se muestra el progreso.

Los valores predeterminados son adecuados para la mayoría de los problemas. Si el solver no converge, compruebe la calidad de la malla y las condiciones de contorno antes de aumentar el número de iteraciones.

El registro del solver muestra un aviso cuando las iteraciones terminan con un error superior al valor de convergencia. El resultado puede ser entonces impreciso. En un grupo de tareas con varias iteraciones, los avisos de las primeras no importan si las últimas no tienen ninguno.
