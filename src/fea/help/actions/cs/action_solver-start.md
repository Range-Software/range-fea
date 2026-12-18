# Spustit řešič

Spustí na pozadí **úlohu řešiče** pro vybraný model.


**Úloha řešiče** provede všechny **kroky úlohy** podle nastavení v dialogu **Vybrat úlohu**.

Model, který ještě nebyl uložen, je třeba nejprve uložit. Poté se zkontroluje nastavení a dialog vypíše:

- **Chyby** - je třeba je opravit před spuštěním řešiče, například nevybranou úlohu, chybějící materiál nebo okrajovou podmínku.
- **Upozornění** - řešič lze spustit, ale nastavení by se mělo zkontrolovat.

Pokud model již obsahuje výsledky, zaškrtnutím **Restartovat řešič / pokračovat** se bude pokračovat od nich místo začínání od začátku.

Průběh se zobrazuje v záložce **Výstup procesu** a mezitím lze pokračovat v práci. Když řešič skončí, výsledky se do modelu načtou automaticky.
