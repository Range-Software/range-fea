# Nastavit maticový řešič úloh

Nastavení podrobností maticového řešiče pro vybraný model. Možnosti se mohou lišit podle použitého **typu úlohy**.

Řešič převede úlohu na velkou soustavu lineárních rovnic, která se řeší v iteracích. Používají se dvě metody:

- **CG** - například teplo, napětí, elektrostatika a potenciálové úlohy.
- **GMRES** - například proudění, záření tepla a teplo nebo částice unášené tekutinou. Její práce se dělí na **Počet vnitřních iterací** a **Počet vnějších iterací**. Více vnitřních iterací pomáhá dosáhnout konvergence, vyžaduje však více paměti. Výchozí je 200 vnitřních iterací. Jejich počet se sníží, což log uvede, pokud by zabraly více než čtvrtinu paměti počítače. Modely uložené staršími verzemi si ponechají svůj počet, obvykle 10, což je často málo.

Společná nastavení:

- **Hodnota konvergence** - iterace skončí, když chyba klesne pod tuto hodnotu. Chyba je zbytek rovnic vzhledem k jejich pravé straně (zatížení, zdroje a předepsané hodnoty). Menší hodnota je přesnější, ale pomalejší.
- **Frekvence výstupu řešiče** - jak často se vypisuje průběh.

Výchozí hodnoty vyhovují většině úloh. Pokud řešič nekonverguje, zkontrolujte kvalitu sítě a okrajové podmínky dříve, než zvýšíte počet iterací.

Log řešiče zobrazí upozornění, když iterace skončí s chybou nad hodnotou konvergence. Výsledek pak může být nepřesný. Ve skupině úloh s více iteracemi nejsou upozornění z prvních iterací na závadu, pokud se v posledních neobjeví.
