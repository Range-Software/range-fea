# Rekonstruovat povrch

Tato akce znovu trianguluje vybrané povrchy. Sloučí koplanární prvky, odstraní uzly, které neurčují tvar (uzly uvnitř rovinných oblastí a na přímých hranách), a odstraní velmi malé a degenerované prvky.

Stávající uzly se nikdy nepřesouvají, nové uzly vytváří pouze volba kvalitní sítě. Uzly a hrany sdílené s jinými entitami (body, čáry, nevybrané povrchy) zůstávají zachovány, uzavřené povrchy zůstávají uzavřené a nevznikají žádné nové samoprůniky. Zpracovávají se pouze lineární trojúhelníky a objemovou síť je třeba nejprve odstranit.

* **Úhlová tolerance** - největší úhel mezi normálami koplanárních prvků a mezi směry kolineárních hran.
* **Tolerance vzdálenosti** - největší vzdálenost uzlu od roviny (přímky), při které se ještě považuje za koplanární (kolineární).
* **Minimální délka hrany** - hrany kratší než tato hodnota se sloučí. Detaily menší než tato hodnota mohou zaniknout.
* **Úhel degenerovaného prvku** - prvky s nejmenším úhlem pod touto hodnotou se považují za degenerované.
* **Delaunayova triangulace** - na závěr provede Delaunayovu triangulaci povrchu: hrany, u nichž je součet protilehlých úhlů větší než 180 stupňů, se překlopí, pokud se tvar zachová v rámci vzdálenostní tolerance.
* **Kvalitní síť (vložit uzly)** - vloží nové uzly (Delaunayovo zjemnění) tak, aby nejmenší úhel prvků byl alespoň **Úhel kvality** a hrany nebyly delší než **Maximální délka hrany** (nula znamená bez omezení). Nové uzly se umisťují na stávající povrch a na přímé tvarové hrany, takže tvar se zachová. Hrany sdílené s nevybranými entitami se nedělí. Zakřivené povrchy složené z jednotlivě skloněných plošek lze zlepšit jen částečně: úzké plošky delší než maximální délka hrany se nedělí, protože jejich části by byly degenerované. Na ty použijte **Přesíťovat povrch**.

Výchozí tolerance jsou relativní k velikosti vybraných povrchů. Větší tolerance vedou k více zjednodušeným povrchům.

Aby bylo možné hodnoty lépe posoudit, dialog zobrazuje velikost vybraných povrchů, počet jejich prvků a rozsah a medián délek jejich hran a nejmenších úhlů prvků. Pod každou hodnotou se během psaní zobrazuje, co pro vybrané povrchy znamená: kolik sousedních prvků se považuje za koplanární, vzdálenostní tolerance vzhledem k velikosti vybraných povrchů, kolik hran se sloučí, kolik prvků je degenerovaných a kolik prvků a hran ještě nesplňuje úhel kvality a maximální délku hrany.
