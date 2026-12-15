# Přesíťovat povrch

Tato akce nahradí prvky vybraných povrchů dobře tvarovanými prvky, malými v zakřivených a velkými v rovinných oblastech. Použijte ji před generováním objemové sítě, pokud povrch obsahuje mnoho degenerovaných prvků, typicky dlouhé úzké pásy na válcích a zaobleních importovaných modelů.

Tvar se zachová v rámci **Maximální odchylky**. Ostré hrany, hranice povrchů a uzly a hrany sdílené s jinými entitami zůstávají zachovány a uzavřené povrchy zůstávají uzavřené. Zpracovávají se pouze lineární trojúhelníky a objemovou síť je třeba nejprve odstranit.

* **Minimální délka hrany** - cílová délka hrany v silně zakřivených oblastech.
* **Maximální délka hrany** - cílová délka hrany v rovinných oblastech.
* **Maximální odchylka** - největší vzdálenost mezi původním a novým povrchem. Menší hodnoty vedou k většímu počtu prvků v zakřivených oblastech.
* **Úhel ostré hrany** - hrany s větším úhlem mezi normálami sousedních prvků zůstanou zachovány.

Vyberte všechny povrchy tělesa, aby se přesíťovaly i hranice mezi nimi.
