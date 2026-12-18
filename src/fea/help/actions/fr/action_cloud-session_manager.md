# Gestionnaire de sessions Cloud

Configure la connexion à **Range Cloud**.

Paramètres du serveur :

- **Hôte**, **Port public**, **Port privé** - adresse du serveur. Le port public sert à l'inscription, le port privé au travail avec les fichiers et les autres services.
- **Délai d'attente** - durée d'attente d'une réponse, en millisecondes.
- **Certificat** - fichier utilisé pour vérifier l'identité du serveur.
- **Vérification** - rigueur de la vérification du serveur. Conservez **Vérification complète** ; avec les autres options, l'identité du serveur n'est pas entièrement garantie.

Les paramètres du client sont votre clé privée, son mot de passe et votre certificat. Ils prouvent votre identité, **ne communiquez donc à personne la clé privée ni son mot de passe**.

Pour obtenir un certificat :

1. Cliquez sur **Demander un nouveau certificat** et remplissez les champs. **Nom commun** est votre nom d'utilisateur.
2. Cliquez sur **Générer une demande de signature de certificat**.
3. Si vous n'avez pas encore de compte, cliquez sur **Enregistrer un nouvel utilisateur**. Si vous avez déjà un certificat valide, utilisez **Demande directe**.
4. Confirmez l'utilisation de la nouvelle clé et du nouveau certificat.

Les boutons d'envoi d'une requête de test vérifient si le serveur est joignable. Confirmez les modifications avec **OK**.
