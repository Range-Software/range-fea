# Forzar la terminación del solver

Detiene inmediatamente el solver en ejecución.


**Advertencia:** puede provocar datos dañados si el solver estaba escribiendo en el disco en el momento de forzar su terminación.

La acción afecta a **todos** los solvers en ejecución, no solo al modelo seleccionado, y requiere confirmación. Los resultados que aún no se han escrito en el disco se pierden.

Úsela solo si el solver no responde a **Detener solver**. Después use **Recargar resultados** para cargar los resultados guardados antes de la interrupción.
