# Presieťovať povrch

Táto akcia nahradí prvky vybraných povrchov dobre tvarovanými prvkami, malými v zakrivených a veľkými v rovinných oblastiach. Použite ju pred generovaním objemovej siete, ak povrch obsahuje veľa degenerovaných prvkov, typicky dlhé úzke pásy na valcoch a zaobleniach importovaných modelov. **Rekonštruovať povrch** ich odstrániť nedokáže, pretože zachováva existujúce uzly a zlučuje iba rovinné oblasti.

Hrany sa delia, zlučujú a preklápajú a uzly sa posúvajú po pôvodnom povrchu. Tvar sa zachová v rámci hodnoty **Maximálna odchýlka**. Ostré hrany, hranice medzi povrchmi a uzly a hrany zdieľané s inými celkami (body, čiary, nevybrané povrchy) zostávajú zachované, uzavreté povrchy zostávajú uzavreté a nevznikajú žiadne nové samoprieniky. Ak sa to niekde nedá dosiahnuť, ponechajú sa tam pôvodné prvky a ich počet sa zapíše do výstupu aplikácie.

* **Minimálna dĺžka hrany** - cieľová dĺžka hrany v silno zakrivených oblastiach.
* **Maximálna dĺžka hrany** - cieľová dĺžka hrany v rovinných oblastiach.
* **Maximálna odchýlka** - najväčšia vzdialenosť medzi pôvodným a novým povrchom. Menšie hodnoty vedú k väčšiemu počtu prvkov v zakrivených oblastiach. Pod ňou sa zobrazuje hodnota vzhľadom na veľkosť vybraných povrchov.
* **Uhol ostrej hrany** - hrany s väčším uhlom medzi normálami susedných prvkov zostanú zachované.

Dĺžky hrán sú cieľové hodnoty: niektoré hrany sú kratšie alebo dlhšie tam, kde to vyžadujú ostré hrany alebo maximálna odchýlka. Predvolené hodnoty sú relatívne k veľkosti vybraných povrchov. Ak chcete menej prvkov, zväčšite maximálnu odchýlku a minimálnu dĺžku hrany.

Vyberte všetky povrchy telesa, aby sa presieťovali aj hranice medzi nimi. Hrany zdieľané s nevybranými povrchmi sa nemenia a vedľa nich môžu zostať úzke prvky. Spracúvajú sa iba lineárne trojuholníky a objemovú sieť treba najprv odstrániť.
