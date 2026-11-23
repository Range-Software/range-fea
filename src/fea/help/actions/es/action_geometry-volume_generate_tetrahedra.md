# Generar malla tetraédrica

Genera una malla de volumen (tetraédrica).


La **malla de volumen** es necesaria para la mayoría de los **tipos de problema**.


El generador de mallas 3D solo puede generar la malla si:
1. El modelo contiene una superficie cerrada (estanca).
2. Los elementos de superficie no se intersecan entre sí.


Para generar varias mallas de volumen que representen un modelo de material compuesto, debe incluirse una superficie de separación.


## Interfaz gráfica

![Ventana Generar malla](image-Generate_mesh_dialog.png)

- **Comprobar la integridad de la superficie** - útil al generar una malla 3D a partir de un modelo de superficie. Permite detectar errores y posibles problemas de la malla de superficie.
- **Reconstruir la malla (reutilizar los nodos actuales)** - conserva los nodos actuales y solo añade otros nuevos si es necesario.
- **Conservar los resultados calculados** - todos los resultados calculados se transfieren/interpolan a los nuevos nodos y elementos.
- **Malla de calidad** - genera la malla 3D de forma que cumpla los criterios de calidad.
    - **Volumen máximo del elemento** - volumen máximo de cada elemento generado. Ningún elemento debe tener un volumen mayor que el especificado.
    - **Generar función de tamaño de malla** - debe usarse para refinar la malla en las zonas donde se observan diferencias en los resultados.

La siguiente imagen muestra la diferencia en la resolución de la malla cuando se utiliza el mallado adaptativo.

![Ejemplo de malla adaptativa](image-Adaptive_mesh-example.png)
