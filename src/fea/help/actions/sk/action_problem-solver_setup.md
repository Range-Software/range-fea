# Nastaviť maticový riešič úloh

Konfiguruje detaily maticového riešiča pre vybraný model. Možnosti sa môžu líšiť v závislosti od aplikovaného **Typu úlohy**.

Riešič prevedie úlohu na veľkú sústavu lineárnych rovníc, ktorá sa rieši v iteráciách. Používajú sa dve metódy:

- **CG** - napríklad teplo, napätie, elektrostatika a potenciálne úlohy.
- **GMRES** - napríklad prúdenie, sálanie tepla a teplo alebo častice unášané tekutinou. Jej práca sa delí na **Počet vnútorných iterácií** a **Počet vonkajších iterácií**. Viac vnútorných iterácií pomáha dosiahnuť konvergenciu, vyžaduje však viac pamäte. Predvolených je 200 vnútorných iterácií. Ich počet sa zníži, čo log uvedie, ak by zabrali viac ako štvrtinu pamäte počítača. Modely uložené staršími verziami si ponechajú svoj počet, zvyčajne 10, čo je často málo.

Spoločné nastavenia:

- **Konvergenčná hodnota** - iterácie skončia, keď chyba klesne pod túto hodnotu. Chyba je zvyšok rovníc vzhľadom na ich pravú stranu (zaťaženia, zdroje a predpísané hodnoty). Menšia hodnota je presnejšia, ale pomalšia.
- **Frekvencia výstupu riešiča** - ako často sa vypisuje priebeh.

Predvolené hodnoty vyhovujú väčšine úloh. Ak riešič nekonverguje, skontrolujte kvalitu siete a okrajové podmienky skôr, než zvýšite počet iterácií.

Log riešiča zobrazí upozornenie, keď iterácie skončia s chybou nad konvergenčnou hodnotou. Výsledok potom môže byť nepresný. V skupine úloh s viacerými iteráciami upozornenia z prvých iterácií neprekážajú, ak sa v posledných neobjavia.
