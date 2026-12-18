# Gestione sessioni cloud

Configura la connessione a **Range Cloud**.

Impostazioni del server:

- **Host**, **Porta pubblica**, **Porta privata** - indirizzo del server. La porta pubblica serve alla registrazione, quella privata al lavoro con i file e gli altri servizi.
- **Timeout** - quanto attendere una risposta, in millisecondi.
- **Certificato** - file con cui viene verificata l'identità del server.
- **Verifica** - con quale rigore viene verificato il server. Mantenere **Verifica completa**; con le altre opzioni l'identità del server non è pienamente garantita.

Le impostazioni del client sono la chiave privata, la sua password e il certificato dell'utente. Attestano la sua identità, quindi **non condividere con nessuno la chiave privata né la sua password**.

Per ottenere un certificato:

1. Fare clic su **Richiedi nuovo certificato** e compilare i dati. **Nome comune** è il nome utente.
2. Fare clic su **Genera richiesta di firma del certificato**.
3. Se non si ha ancora un account, fare clic su **Registra nuovo utente**. Se si ha già un certificato valido, usare **Richiesta diretta**.
4. Confermare l'uso della nuova chiave e del nuovo certificato.

I pulsanti per inviare una richiesta di prova verificano se il server è raggiungibile. Confermare le modifiche con **OK**.
