# Generovať tetrahedrónovú sieť

Generuje objemovú (tetraedrickú) sieť.


**Objemová sieť** je potrebná pre väčšinu **typov úloh**.


Generátor 3D siete môže vygenerovať sieť, iba ak:
1. Model obsahuje uzavretý (vodotesný) povrch.
2. Povrchové prvky sa navzájom nepretínajú.

Povrch s mnohými degenerovanými (ihlicovitými) prvkami vedie k veľkému počtu malých a zle tvarovaných objemových prvkov a generovanie môže trvať veľmi dlho alebo zlyhať. Ak je degenerovaných viac ako 1 % prvkov, pred generovaním siete sa zobrazí upozornenie s možnosťou najprv otvoriť **Presieťovať povrch**. Po dokončení presieťovania vygenerujte objemovú sieť znova.


Na generovanie viacerých objemových sietí reprezentujúcich model z kompozitného materiálu musí byť zahrnutý oddeľovací povrch.


Sieť vytvára generátor siete **Range**, vyvinutý ako súčasť Range FEA. Vyžaduje, aby povrchové prvky v miestach dotyku zdieľali celé hrany.

Algoritmy generátora Range, kritériá kvality, obmedzenia a vypracovaný príklad nájdete v dokumente [Generátor siete Range - Teoretický manuál a používateľská príručka](../../theory/sk/theory_range_mesh.md).

## Rozhranie

![Dialóg generovania siete](image-Generate_mesh_dialog.png)

- **Rád prvkov** - rád generovaných prvkov.
    - **Lineárne (prvý rád)** - prvky s uzlami iba vo vrcholoch.
    - **Kvadratické (druhý rád)** - prvky s ďalším uzlom v strede každej hrany: 10-uzlové tetraédre, 6-uzlové trojuholníky a 3-uzlové čiary. Hrany zostávajú rovné, takže tvar modelu sa nemení. Ak model už má objemovú sieť, predvolí sa rád jej prvkov.
- **Overiť celistvosť povrchu** - užitočné pri generovaní 3D siete z povrchového modelu. Dokáže odhaliť chyby povrchovej siete a možné problémy.
- **Znovu vygenerovať sieť (zachovať existujúce uzly)** - zachová aktuálne uzly a nové pridá iba v prípade potreby.
- **Ponechať vypočítané výsledky** - všetky vypočítané výsledky sa namapujú/interpolujú na nové uzly a prvky.
- **Kvalitná sieť** - vygeneruje 3D sieť spĺňajúcu kritériá kvality.
    - **Maximálny objem prvku** - maximálny objem každého vygenerovaného prvku. Žiadny prvok by nemal mať väčší objem, ako je zadaný. Pod poľom dialóg zobrazuje dĺžku hrany pravidelného štvorstena s týmto objemom a odhadovaný rozsah počtu vygenerovaných prvkov (typicky približne dvojnásobok uzavretého objemu vydeleného maximálnym objemom prvku). Tenké časti, malé detaily a jemná povrchová triangulácia vedú k väčšiemu počtu prvkov, ako je odhadnutý.
    - **Vygenerovať funkciu veľkosti siete** - zjemní sieť tam, kde sa vybraný výsledok na jednotku vzdialenosti rýchlo mení, vrátane zmien smeru vektora. Oblasti s konštantným výsledkom alebo zanedbateľným gradientom použijú najväčšiu požadovanú veľkosť. Maximálny objem prvku a kritériá kvality platia naďalej; ak má rozlíšenie riadiť pole veľkosti, použite hrubý limit objemu alebo `0`.

Nasledujúci obrázok ukazuje rozdiel v rozlíšení siete pri použití adaptívneho sieťovania.

![Príklad adaptívnej siete](image-Adaptive_mesh-example.png)
