# Gestor de sesiones en la nube

Configura la conexión con **Range Cloud**.

Ajustes del servidor:

- **Host**, **Puerto público**, **Puerto privado** - dirección del servidor. El puerto público se usa para el registro, el privado para trabajar con archivos y otros servicios.
- **Tiempo de espera** - cuánto tiempo se espera una respuesta, en milisegundos.
- **Certificado** - archivo con el que se verifica la identidad del servidor.
- **Verificación** - con qué rigor se verifica el servidor. Mantenga **Verificación completa**; con las demás opciones la identidad del servidor no está totalmente garantizada.

Los ajustes del cliente son su clave privada, la contraseña de esta y su certificado. Acreditan su identidad, por lo que **no debe compartir con nadie la clave privada ni su contraseña**.

Para obtener un certificado:

1. Haga clic en **Solicitar un nuevo certificado** y rellene los datos. **Nombre común** es su nombre de usuario.
2. Haga clic en **Generar solicitud de firma de certificado**.
3. Si aún no tiene una cuenta, haga clic en **Registrar un nuevo usuario**. Si ya tiene un certificado válido, use **Solicitud directa**.
4. Confirme que se deben usar la clave y el certificado nuevos.

Los botones para enviar una solicitud de prueba comprueban si se puede acceder al servidor. Confirme los cambios con **Aceptar**.
