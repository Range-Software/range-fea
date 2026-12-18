# Cerrar agujero

Cierra un agujero en la superficie.

Para cerrar un agujero, primero debe seleccionarse (señalarse) su borde.

![Agujero en la superficie](image-surface_hole.png)

Para señalar una arista, mantenga pulsado **Ctrl + Mayús** (**⌘ Command + ⇧ Shift** en macOS) y haga clic en el borde del agujero. Basta con una arista, el resto del contorno se encuentra automáticamente. Los agujeros se cierran de uno en uno.

El agujero se rellena con triángulos que solo usan los nodos existentes de su contorno. Los agujeros planos dan el mejor resultado; en un agujero curvo grande, la parte nueva no sigue la curvatura. Use **Remallar superficie** para mejorar la forma de los elementos nuevos.

Solo una superficie cerrada se puede rellenar con una malla de volumen. El cambio se puede revertir con **Deshacer**.
