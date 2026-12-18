# Dividir elementos intersecados

Detecta y divide (repara) los elementos de superficie que se intersecan.

Los elementos que se cruzan se dividen a lo largo de su intersección, de modo que las superficies comparten allí nodos y aristas. No se puede generar correctamente una malla de volumen sobre una superficie con elementos intersecados.

**Número de iteraciones** limita cuántas veces se repite la búsqueda, ya que la división puede revelar nuevas intersecciones. El valor predeterminado es 3. Si quedan intersecciones, ejecute de nuevo la acción con un valor mayor. Compruebe el resultado con **Buscar elementos intersecados**.

La división puede crear elementos pequeños o estrechos. Use **Remallar superficie** para mejorarlos. El cambio se puede revertir con **Deshacer**.
