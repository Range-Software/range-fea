# Iniciar solver

Inicia en segundo plano la **tarea del solver** para el modelo seleccionado.


La **tarea del solver** ejecuta todas las **tareas de problema** tal como se definen en **Seleccionar problema**.

Un modelo que aún no se ha guardado debe guardarse primero. Después se comprueba la configuración y el cuadro de diálogo enumera:

- **Errores** - deben corregirse antes de poder iniciar el solver, por ejemplo si no hay ningún problema seleccionado o falta un material o una condición de contorno.
- **Advertencias** - el solver se puede iniciar, pero conviene revisar la configuración.

Si el modelo ya contiene resultados, marque **Reiniciar el solver / continuar** para continuar a partir de ellos en lugar de empezar desde el principio.

El progreso se muestra en **Salida del proceso** y mientras tanto puede seguir trabajando. Cuando el solver termina, los resultados se cargan automáticamente en el modelo.
