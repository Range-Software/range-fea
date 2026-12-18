# Nastaviť maticový riešič úloh

Konfiguruje detaily maticového riešiča pre vybraný model. Možnosti sa môžu líšiť v závislosti od aplikovaného **Typu úlohy**.

Riešič prevedie úlohu na veľkú sústavu lineárnych rovníc, ktorá sa rieši v iteráciách. Používajú sa dve metódy:

- **CG** - napríklad teplo, napätie, elektrostatika a potenciálne úlohy.
- **GMRES** - napríklad prúdenie a teplo alebo častice unášané tekutinou. Jej práca sa delí na **Počet vnútorných iterácií** a **Počet vonkajších iterácií**. Viac vnútorných iterácií pomáha dosiahnuť konvergenciu, vyžaduje však viac pamäte.

Spoločné nastavenia:

- **Konvergenčná hodnota** - iterácie skončia, keď chyba klesne pod túto hodnotu. Menšia hodnota je presnejšia, ale pomalšia.
- **Frekvencia výstupu riešiča** - ako často sa vypisuje priebeh.

Predvolené hodnoty vyhovujú väčšine úloh. Ak riešič nekonverguje, skontrolujte kvalitu siete a okrajové podmienky skôr, než zvýšite počet iterácií.
