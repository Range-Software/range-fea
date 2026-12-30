# Otvoriť model
Otvorí predtým uložený model.

Okrem súborov modelu Range je možné otvoriť aj geometriu vo formátoch RAW, STL a STEP (*.step, *.stp). Telesá a škrupiny zo súboru STEP sa prevedú na trojuholníkové siete, každé teleso sa stane samostatným povrchom a súradnice sa prepočítajú na metre.

Ak relácia už obsahuje modely, program sa opýta, či ich otvoreným modelom **Nahradiť**, alebo ho k nim **Pridať**. Nahradené modely sa zatvoria a ich neuložené zmeny sa stratia, ale až po úspešnom načítaní nového modelu. Kým beží riešič, modely nemožno nahradiť. Ak súbor vytvorila novšia verzia programu, je potrebné potvrdenie, pretože niektoré údaje sa nemusia načítať správne.

Po otvorení importovanej geometrie sa odporúča skontrolovať ju akciami **Nájsť pretínajúce sa prvky** a **Nájsť trieskové prvky**. Súbory RAW a STL neobsahujú jednotky a ich súradnice sa považujú za metre; na prevod použite **Škálovať, presunúť, otočiť**.
