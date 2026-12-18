# Přesíťovat povrch

Tato akce nahradí prvky vybraných povrchů dobře tvarovanými prvky, malými v zakřivených a velkými v rovinných oblastech. Použijte ji před generováním objemové sítě, pokud povrch obsahuje mnoho degenerovaných prvků, typicky dlouhé úzké pásy na válcích a zaobleních importovaných modelů. **Rekonstruovat povrch** je odstranit nedokáže, protože zachovává stávající uzly a slučuje pouze rovinné oblasti.

Hrany se dělí, slučují a překlápějí a uzly se posouvají po původním povrchu. Tvar se zachová v rámci hodnoty **Maximální odchylka**. Ostré hrany, hranice mezi povrchy a uzly a hrany sdílené s jinými entitami (body, čáry, nevybrané povrchy) zůstávají zachovány, uzavřené povrchy zůstávají uzavřené a nevznikají žádné nové samoprůniky. Pokud toho někde nelze dosáhnout, ponechají se tam původní prvky a jejich počet se zapíše do výstupu aplikace.

* **Minimální délka hrany** - cílová délka hrany v silně zakřivených oblastech.
* **Maximální délka hrany** - cílová délka hrany v rovinných oblastech.
* **Maximální odchylka** - největší vzdálenost mezi původním a novým povrchem. Menší hodnoty vedou k většímu počtu prvků v zakřivených oblastech. Pod ní se zobrazuje hodnota vzhledem k velikosti vybraných povrchů.
* **Úhel ostré hrany** - hrany s větším úhlem mezi normálami sousedních prvků zůstanou zachovány.

Délky hran jsou cílové hodnoty: některé hrany jsou kratší nebo delší tam, kde to vyžadují ostré hrany nebo maximální odchylka. Výchozí hodnoty jsou relativní k velikosti vybraných povrchů. Chcete-li méně prvků, zvětšete maximální odchylku a minimální délku hrany.

Vyberte všechny povrchy tělesa, aby se přesíťovaly i hranice mezi nimi. Hrany sdílené s nevybranými povrchy se nemění a vedle nich mohou zůstat úzké prvky. Zpracovávají se pouze lineární trojúhelníky a objemovou síť je třeba nejprve odstranit.
