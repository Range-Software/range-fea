# Cloud-Sitzungsverwaltung

Richtet die Verbindung zur **Range Cloud** ein.

Einstellungen des Servers:

- **Host**, **Öffentlicher Port**, **Privater Port** - Adresse des Servers. Der öffentliche Port dient der Registrierung, der private der Arbeit mit Dateien und anderen Diensten.
- **Zeitlimit** - wie lange auf eine Antwort gewartet wird, in Millisekunden.
- **Zertifikat** - Datei, mit der die Identität des Servers überprüft wird.
- **Überprüfung** - wie streng der Server überprüft wird. Behalten Sie **Vollständige Überprüfung** bei; mit den anderen Optionen ist die Identität des Servers nicht vollständig gewährleistet.

Die Einstellungen des Clients sind Ihr privater Schlüssel, sein Passwort und Ihr Zertifikat. Sie weisen Ihre Identität nach, **geben Sie den privaten Schlüssel und sein Passwort daher an niemanden weiter**.

So erhalten Sie ein Zertifikat:

1. Klicken Sie auf **Neues Zertifikat anfordern** und füllen Sie die Angaben aus. **Allgemeiner Name** ist Ihr Benutzername.
2. Klicken Sie auf **Zertifikatsignierungsanforderung erzeugen**.
3. Wenn Sie noch kein Konto haben, klicken Sie auf **Neuen Benutzer registrieren**. Haben Sie bereits ein gültiges Zertifikat, verwenden Sie **Direkte Anfrage**.
4. Bestätigen Sie, dass der neue Schlüssel und das neue Zertifikat verwendet werden sollen.

Die Schaltflächen zum Senden einer Testanfrage prüfen, ob der Server erreichbar ist. Bestätigen Sie die Änderungen mit **OK**.
