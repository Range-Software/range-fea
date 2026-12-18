# Rozdělit protínající se prvky

Najde a rozdělí (opraví) protínající se prvky povrchu.

Prvky, které se navzájem kříží, se rozdělí podél průniku, takže povrchy tam mají společné uzly a hrany. Na povrchu s protínajícími se prvky nelze správně vytvořit objemovou síť.

**Počet iterací** omezuje, kolikrát se hledání zopakuje, protože rozdělením se mohou objevit další průniky. Výchozí hodnota je 3. Pokud některé průniky zůstanou, spusťte akci znovu s vyšší hodnotou. Výsledek zkontrolujte akcí **Najít protínající se prvky**.

Rozdělením mohou vzniknout malé nebo úzké prvky. K jejich zlepšení použijte **Přesíťovat povrch**. Změnu lze vrátit akcí **Zpět**.
