# Generar malla tetraédrica

Genera una malla de volumen (tetraédrica).


La **malla de volumen** es necesaria para la mayoría de los **tipos de problema**.


El generador de mallas 3D solo puede generar la malla si:
1. El modelo contiene una superficie cerrada (estanca).
2. Los elementos de superficie no se intersecan entre sí.

Una superficie con muchos elementos astilla da lugar a muchos elementos de volumen pequeños y mal formados, y la generación puede tardar mucho o fallar. Si más del 1 % de los elementos son astillas, antes de generar la malla se muestra una advertencia con la opción de abrir primero **Remallar superficie**. Genere de nuevo la malla de volumen cuando haya terminado el remallado.


Para generar varias mallas de volumen que representen un modelo de material compuesto, debe incluirse una superficie de separación.


La malla la genera el generador de mallas **Range**, desarrollado como parte de Range FEA. Requiere que los elementos de superficie compartan aristas completas allí donde se tocan.

Para conocer los algoritmos del generador Range, los criterios de calidad, las limitaciones y un ejemplo resuelto, consulte [Generador de mallas Range - Manual de teoría y guía del usuario](../../theory/es/theory_range_mesh.md).

## Interfaz gráfica

![Ventana Generar malla](image-Generate_mesh_dialog.png)

- **Orden de los elementos** - orden de los elementos generados.
    - **Lineal (primer orden)** - elementos con nodos solo en los vértices.
    - **Cuadrático (segundo orden)** - elementos con un nodo adicional en el centro de cada arista: tetraedros de 10 nodos, triángulos de 6 nodos y líneas de 3 nodos. Las aristas siguen siendo rectas, por lo que la forma del modelo no cambia. Si el modelo ya tiene una malla de volumen, se preselecciona el orden de sus elementos.
- **Comprobar la integridad de la superficie** - útil al generar una malla 3D a partir de un modelo de superficie. Permite detectar errores y posibles problemas de la malla de superficie.
- **Reconstruir la malla (reutilizar los nodos actuales)** - conserva los nodos actuales y solo añade otros nuevos si es necesario.
- **Conservar los resultados calculados** - todos los resultados calculados se transfieren/interpolan a los nuevos nodos y elementos.
- **Malla de calidad** - genera la malla 3D de forma que cumpla los criterios de calidad.
    - **Volumen máximo del elemento** - volumen máximo de cada elemento generado. Ningún elemento debe tener un volumen mayor que el especificado. Debajo del campo, el cuadro de diálogo muestra la longitud de arista de un tetraedro regular con este volumen y un rango estimado del número de elementos generados (normalmente alrededor del doble del volumen encerrado dividido por el volumen máximo del elemento). Las partes delgadas, los detalles pequeños y una triangulación fina de la superficie dan más elementos de los estimados.
    - **Generar función de tamaño de malla** - refina donde el resultado seleccionado cambia rápidamente por unidad de distancia, incluidos los cambios de dirección de un vector. Las regiones de valor constante o de gradiente despreciable usan el mayor tamaño solicitado. El volumen máximo del elemento y los criterios de calidad siguen aplicándose; use un límite de volumen grueso o `0` para que el campo de tamaño controle la resolución.

La siguiente imagen muestra la diferencia en la resolución de la malla cuando se utiliza el mallado adaptativo.

![Ejemplo de malla adaptativa](image-Adaptive_mesh-example.png)
