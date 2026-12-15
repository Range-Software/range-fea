# Presieťovať povrch

Táto akcia nahradí prvky vybraných povrchov dobre tvarovanými prvkami, malými v zakrivených a veľkými v rovinných oblastiach. Použite ju pred generovaním objemovej siete, ak povrch obsahuje veľa degenerovaných prvkov, typicky dlhé úzke pásy na valcoch a zaobleniach importovaných modelov.

Tvar sa zachová v rámci **Maximálnej odchýlky**. Ostré hrany, hranice povrchov a uzly a hrany zdieľané s inými entitami zostávajú zachované a uzavreté povrchy zostávajú uzavreté. Spracúvajú sa iba lineárne trojuholníky a objemovú sieť je potrebné najprv odstrániť.

* **Minimálna dĺžka hrany** - cieľová dĺžka hrany v silno zakrivených oblastiach.
* **Maximálna dĺžka hrany** - cieľová dĺžka hrany v rovinných oblastiach.
* **Maximálna odchýlka** - najväčšia vzdialenosť medzi pôvodným a novým povrchom. Menšie hodnoty vedú k väčšiemu počtu prvkov v zakrivených oblastiach.
* **Uhol ostrej hrany** - hrany s väčším uhlom medzi normálami susedných prvkov zostanú zachované.

Vyberte všetky povrchy telesa, aby sa presieťovali aj hranice medzi nimi.
