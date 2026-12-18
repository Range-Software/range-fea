# Správce relací v Cloudu

Nastavit připojení ke službě **Range Cloud**.

Nastavení serveru:

- **Hostitel**, **Veřejný port**, **Soukromý port** - adresa serveru. Veřejný port se používá k registraci, soukromý k práci se soubory a dalšími službami.
- **Časový limit** - jak dlouho čekat na odpověď, v milisekundách.
- **Certifikát** - soubor, kterým se ověřuje totožnost serveru.
- **Ověření** - jak přísně se server ověřuje. Ponechte **Úplné ověření**; u ostatních možností není totožnost serveru plně zaručena.

Nastavení klienta tvoří váš soukromý klíč, jeho heslo a váš certifikát. Prokazují vaši totožnost, proto **soukromý klíč ani jeho heslo nikomu neposkytujte**.

Jak získat certifikát:

1. Klikněte na **Požádat o nový certifikát** a vyplňte údaje. **Běžný název** je vaše uživatelské jméno.
2. Klikněte na **Vygenerovat žádost o podepsání certifikátu**.
3. Pokud ještě nemáte účet, klikněte na **Registrovat nového uživatele**. Máte-li již platný certifikát, použijte **Požádat přímo**.
4. Potvrďte, že se má použít nový klíč a certifikát.

Tlačítka pro odeslání testovacího požadavku ověří, zda je server dostupný. Změny potvrďte tlačítkem **OK**.
