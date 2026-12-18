# Sincronizar normales

Esta acción recorre todos los elementos de superficie vecinos (conectados) y sincroniza sus normales para que apunten en una dirección «similar».

Se procesan todas las superficies de los modelos seleccionados, no hace falta seleccionar entidades. En los cuerpos cerrados las normales se orientan hacia fuera.

Las normales incoherentes son frecuentes en geometría importada y se reconocen por manchas plateadas en la superficie, ya que la cara trasera de los elementos se muestra en plateado. Pueden provocar, por ejemplo, una dirección incorrecta de la presión. El cambio se puede revertir con **Deshacer**.
