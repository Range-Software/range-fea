# Escalar, trasladar, rotar

Aplica operaciones geométricas a la geometría del modelo seleccionado.


Si se marca **Barrer nodos**, se pueden crear superficies barridas, extruidas y de revolución.

Los valores se definen en las pestañas **Escala**, **Rotar** y **Trasladar**. Si se combinan, la geometría primero se rota, luego se escala y por último se traslada. Escalar es útil para convertir unidades; por ejemplo, la escala 0,001 convierte milímetros en metros.

**Aplicar a** determina qué entidades cambian: todas, las seleccionadas en el árbol del modelo, las señaladas en el área 3D o las visibles. Si solo cambia una parte del modelo, están disponibles estas opciones:

- **Incluir nodos compartidos** - también se mueven los nodos compartidos con el resto del modelo. De lo contrario, permanecen en su sitio.
- **Separar/dividir nodos compartidos** - la parte modificada se separa del resto del modelo.
- **Barrer nodos** - el espacio entre la posición original y la nueva se rellena con elementos nuevos. **Pasos de barrido** es el número de sus capas; las formas de revolución necesitan más pasos para ser suaves.

El cambio se puede revertir con **Deshacer**.
