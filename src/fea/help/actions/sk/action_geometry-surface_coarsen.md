# Znížiť jemnosť povrchu

Táto akcia zjednoduší vybrané povrchy odstránením malých prvkov. Prvok, ktorého najkratšia hrana je kratšia ako **Dĺžka hrany** alebo ktorého plocha je menšia ako **Obsah prvku**, sa odstráni zlúčením oboch uzlov jeho najkratšej hrany. Postup sa opakuje, kým nezostane žiadny prvok, ktorý by sa dal odstrániť.

Tvar povrchu sa môže zmeniť o polovicu hodnoty **Dĺžka hrany** (alebo hrany rovnostranného trojuholníka s plochou **Obsah prvku**, ak je dlhšia). Prvky zostanú zachované, ak by ich odstránenie zmenilo tvar viac, preložilo povrch alebo ho roztrhlo; ich počet sa zapíše do výstupu aplikácie. Na zjednodušenie povrchu bez zmeny tvaru použite **Rekonštruovať povrch**. Na nahradenie zle tvarovaných prvkov použite **Presieťovať povrch**.

* **Dĺžka hrany** - odstránia sa prvky, ktorých najkratšia hrana je kratšia ako táto hodnota.
* **Obsah prvku** - odstránia sa prvky s plochou menšou ako táto hodnota.

Aby sa hodnoty dali lepšie posúdiť, dialóg zobrazuje veľkosť vybraných povrchov, počet ich prvkov a rozsah a medián najkratších hrán a plôch prvkov. Pod každou hodnotou sa počas písania zobrazuje, koľko prvkov je pod ňou, a pri ploche aj hrana rovnostranného trojuholníka s touto plochou. Zobrazí sa aj počet prvkov odstránených v prvom prechode; v ďalších prechodoch sa môžu odstrániť ďalšie, pretože zlúčené uzly menia svoje okolie, a niektoré prvky môžu zostať zachované.
