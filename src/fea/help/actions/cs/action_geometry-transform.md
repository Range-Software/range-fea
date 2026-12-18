# Škálovat, posunout, otočit

Provede geometrické operace s vybranou geometrií modelu.


Je-li zaškrtnuto **Vytáhnout uzly**, lze vytvořit tažené, vytažené a rotační povrchy.

Hodnoty se nastavují v záložkách **Měřítko**, **Otočit** a **Posunout**. Pokud se zkombinují, geometrie se nejprve otočí, poté změní měřítko a nakonec se posune. Změna měřítka je užitečná pro převod jednotek, například měřítko 0,001 převede milimetry na metry.

**Použít na** určuje, které entity se změní: všechny, vybrané ve stromu modelu, označené v 3D oblasti nebo viditelné. Mění-li se pouze část modelu, jsou dostupné tyto možnosti:

- **Zahrnout sdílené uzly** - přesunou se i uzly společné se zbytkem modelu. Jinak zůstanou na místě.
- **Odpojit/rozdělit sdílené uzly** - měněná část se oddělí od zbytku modelu.
- **Vytáhnout uzly** - mezera mezi původní a novou polohou se vyplní novými prvky. **Počet kroků vytažení** je počet jejich vrstev; rotační tvary potřebují k hladkosti více kroků.

Změnu lze vrátit akcí **Zpět**.
