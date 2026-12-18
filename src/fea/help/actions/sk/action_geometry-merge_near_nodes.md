# Zlúčiť blízke uzly

Zlúči uzly do jedného, ak je ich vzájomná vzdialenosť menšia ako zadaná tolerancia.

Nastavte **Tolerancia** v metroch. Dialóg ponúkne najmenšiu vzdialenosť medzi uzlami nájdenú v modeli. Akcia sa použije na všetky vybrané modely.

Zlúčením sa spoja povrchy, ktoré sa iba dotýkajú, a uzavrú sa úzke medzery, čo je často potrebné pri geometrii importovanej zo súborov STL. **Ak je tolerancia príliš veľká**, drobné detaily modelu sa stratia. Začnite malou hodnotou a postupne ju zvyšujte.

Počet zlúčených uzlov sa zapíše do výstupu aplikácie. Zmenu možno vrátiť akciou **Naspäť**.
