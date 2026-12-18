# Rekonštruovať povrch

Táto akcia znovu vytrianguluje vybrané povrchy. Zlúči koplanárne prvky, odstráni uzly, ktoré neurčujú tvar (uzly vnútri rovinných oblastí a na priamych hranách), a odstráni veľmi malé a degenerované prvky.

Existujúce uzly sa nikdy nepresúvajú, nové uzly vytvára iba voľba kvalitnej siete. Uzly a hrany zdieľané s inými celkami (body, čiary, nevybrané povrchy) zostávajú zachované, uzavreté povrchy zostávajú uzavreté a nevznikajú žiadne nové samoprieniky. Spracúvajú sa iba lineárne trojuholníky a objemovú sieť treba najprv odstrániť.

* **Uhlová tolerancia** - najväčší uhol medzi normálami koplanárnych prvkov a medzi smermi kolineárnych hrán.
* **Tolerancia vzdialenosti** - najväčšia vzdialenosť uzla od roviny (priamky), pri ktorej sa ešte považuje za koplanárny (kolineárny).
* **Minimálna dĺžka hrany** - hrany kratšie ako táto hodnota sa zlúčia. Detaily menšie ako táto hodnota môžu zaniknúť.
* **Uhol degenerovaného prvku** - prvky s najmenším uhlom pod touto hodnotou sa považujú za degenerované.
* **Delaunayova triangulácia** - na záver vykoná Delaunayovu trianguláciu povrchu: hrany, pri ktorých je súčet protiľahlých uhlov väčší ako 180 stupňov, sa preklopia, ak sa tvar zachová v rámci vzdialenostnej tolerancie.
* **Kvalitná sieť (vložiť uzly)** - vloží nové uzly (Delaunayovo zjemnenie) tak, aby najmenší uhol prvkov bol aspoň **Uhol kvality** a hrany neboli dlhšie ako **Maximálna dĺžka hrany** (nula znamená bez obmedzenia). Nové uzly sa umiestňujú na existujúci povrch a na priame tvarové hrany, takže tvar sa zachová. Hrany zdieľané s nevybranými celkami sa nedelia. Zakrivené povrchy zložené z jednotlivo sklonených plôšok možno zlepšiť iba čiastočne: úzke plôšky dlhšie ako maximálna dĺžka hrany sa nedelia, pretože ich časti by boli degenerované. Na tie použite **Presieťovať povrch**.

Predvolené tolerancie sú relatívne k veľkosti vybraných povrchov. Väčšie tolerancie vedú k viac zjednodušeným povrchom.

Aby sa hodnoty dali lepšie posúdiť, dialóg zobrazuje veľkosť vybraných povrchov, počet ich prvkov a rozsah a medián dĺžok ich hrán a najmenších uhlov prvkov. Pod každou hodnotou sa počas písania zobrazuje, čo pre vybrané povrchy znamená: koľko susedných prvkov sa považuje za koplanárne, vzdialenostná tolerancia vzhľadom na veľkosť vybraných povrchov, koľko hrán sa zlúči, koľko prvkov je degenerovaných a koľko prvkov a hrán ešte nespĺňa uhol kvality a maximálnu dĺžku hrany.
