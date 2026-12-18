# Sjednocení

Sjednocení je booleovská operace mezi dvěma protínajícími se povrchy, jejímž výsledkem je jeden povrch.


Všechny prvky, které leží uvnitř uzavřeného povrchu, budou odstraněny.

Najednou lze spojit libovolný počet povrchů, ve stromu modelu však musí být vybrány alespoň dva. Výsledek uzavírá prostor všech z nich a vnitřní stěny se odstraní. Povrchové entity zůstanou zachovány, takže jim lze nadále přiřadit různé okrajové podmínky.

Všechny vybrané povrchy musí patřit jednomu modelu a každý z nich musí být uzavřený, bez děr. Pokud povrch není uzavřený, použijte nejprve **Uzavřít díru** nebo **Sloučit blízké uzly**.

Protínající se prvky se nejprve rozdělí podél průniku a poté se odstraní nepotřebné. Změnu lze vrátit akcí **Zpět**.
