# Nastavit maticový řešič úloh

Nastavení podrobností maticového řešiče pro vybraný model. Možnosti se mohou lišit podle použitého **typu úlohy**.

Řešič převede úlohu na velkou soustavu lineárních rovnic, která se řeší v iteracích. Používají se dvě metody:

- **CG** - například teplo, napětí, elektrostatika a potenciálové úlohy.
- **GMRES** - například proudění a teplo nebo částice unášené tekutinou. Její práce se dělí na **Počet vnitřních iterací** a **Počet vnějších iterací**. Více vnitřních iterací pomáhá dosáhnout konvergence, vyžaduje však více paměti.

Společná nastavení:

- **Hodnota konvergence** - iterace skončí, když chyba klesne pod tuto hodnotu. Menší hodnota je přesnější, ale pomalejší.
- **Frekvence výstupu řešiče** - jak často se vypisuje průběh.

Výchozí hodnoty vyhovují většině úloh. Pokud řešič nekonverguje, zkontrolujte kvalitu sítě a okrajové podmínky dříve, než zvýšíte počet iterací.
