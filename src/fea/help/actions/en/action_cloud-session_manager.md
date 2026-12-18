# Cloud session manager

Set up the connection to **Range Cloud**.

Server settings:

- **Host**, **Public port**, **Private port** - address of the server. The public port is used for registration, the private one for work with files and other services.
- **Timeout** - how long to wait for an answer, in milliseconds.
- **Certificate** - file used to verify the identity of the server.
- **Verification** - how strictly the server is verified. Keep **Full verification**; with the other options the identity of the server is not fully guaranteed.

Client settings are your private key, its password and your certificate. They prove your identity, so **do not share the private key or its password with anyone**.

To get a certificate:

1. Click **Request new certificate** and fill in the details. **Common name** is your user name.
2. Click **Generate certificate signing request**.
3. If you do not have an account yet, click **Register new user**. If you already have a valid certificate, use **Direct request**.
4. Confirm that the new key and certificate should be used.

The buttons for sending a test request check whether the server can be reached. Confirm the changes with **OK**.
