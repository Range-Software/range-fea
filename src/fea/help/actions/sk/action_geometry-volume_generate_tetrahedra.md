# Generovať tetraedrálnu sieť

Generuje objemovú (tetraedrálnu) sieť.


**Objemová sieť** je potrebná pre väčšinu **typov úloh**.


Generátor 3D siete môže generovať sieť iba ak:
1. Model obsahuje uzavretú (nepriepustnú) plochu.
2. Povrchové prvky sa navzájom nepretínajú.


Na generovanie viacerých objemových sietí reprezentujúcich model s kompozitným materiálom musí byť zahrnutá oddeľovacia plocha.


## Rozhranie

![Dialóg generovania siete](image-Generate_mesh_dialog.png)

- **Skontrolovať integritu plochy** – užitočné pri generovaní 3D siete z povrchového modelu. Dokáže detekovať chyby povrchovej siete a potenciálne problémy.
- **Rekonštruovať sieť (zachovať aktuálne uzly)** – zachová aktuálne uzly a pridá nové iba v prípade potreby.
- **Zachovať vypočítané výsledky** – všetky vypočítané výsledky budú namapované/interpolované na nové uzly a prvky.
- **Kvalitná sieť** – generuje 3D sieť podľa kritérií kvality.
    - **Maximálny objem prvku** – maximálny objem každého vygenerovaného prvku. Žiadny prvok by nemal mať väčší objem, ako je zadaný.
    - **Generovať funkciu veľkosti siete** – malo by sa použiť na zjemnenie siete na miestach, kde sú zistené rozdiely vo výsledkoch.

Nasledujúci obrázok zobrazuje rozdiel v rozlíšení siete pri použití adaptívneho sieťovania.

![Príklad adaptívnej siete](image-Adaptive_mesh-example.png)
