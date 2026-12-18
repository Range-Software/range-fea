# Generátor siete Range - Teoretický manuál a používateľská príručka

Tento dokument opisuje tetraedrický generátor siete Range FEA,
`range-element-lib`: geometriu, ktorú prijíma, algoritmy, ktorými ju vypĺňa
prvkami, význam jeho nastavení kvality, grafické používateľské rozhranie a
vypracovaný príklad sieťovania.

Generátor **Range** používa dialóg **Generovať 3D sieť** na tvorbu
tetraedrických objemových sietí.

Generátor pripravuje diskretizáciu, na ktorej sa rieši fyzikálna úloha. Nerieši
žiadnu rovnicu poľa, nepriraďuje materiály a nepreukazuje, že riešenie nezávisí
od siete. Tieto časti analýzy vysvetľujú príslušné manuály úloh, napríklad
[Prúdenie tekutín](theory_fluid.md) a [Prestup tepla](theory_heat.md).

**Obsah**

1. [Teoretický základ](#1-teoretický-základ)
2. [Grafické používateľské rozhranie](#2-grafické-používateľské-rozhranie)
3. [Tutoriál - sieť jednotkovej kocky](#3-tutoriál---sieť-jednotkovej-kocky)
4. [Kontrola siete](#4-kontrola-siete)
5. [Obmedzenia a riešenie problémov](#5-obmedzenia-a-riešenie-problémov)
6. [Rozhranie knižnice](#6-rozhranie-knižnice)

---

## 1. Teoretický základ

### 1.1 Oblasť, vstupná geometria a väzby

Nech `Omega` je trojrozmerná oblasť, ktorá sa má sieťovať. Jej hranica je daná
rovinnými trojuholníkmi. Ďalšie trojuholníky môžu vnútri `Omega` oddeľovať
materiály alebo podoblasti a predpísané hrany môžu predstavovať čiary alebo
geometrické prvky, ktoré musia sieťovanie prežiť.

Takýto opis je **po častiach lineárny komplex**: geometria sa skladá z bodov,
priamych úsečiek a rovinných častí. Zakrivený povrch z CAD je reprezentovaný
svojimi povrchovými trojuholníkmi; generátor nemá k dispozícii pôvodný povrch
CAD, na ktorý by mohol nový uzol premietnuť.

| Vstup | Význam |
|---|---|
| Uzly | Súradnice, voliteľná značka bodu a voliteľná kladná hodnota veľkosti siete |
| Trojuholníky | Vonkajšia hranica a vnútorné rozhrania so značkami povrchov |
| Hrany | Predpísané úsečky so značkami čiar |
| Existujúce tetraédre | Voliteľné zdrojové objemy a rozhrania na rekonštrukciu |

Značky sú celočíselné identifikátory. Umožňujú aplikácii priradiť vygenerované
entity späť ku skupinám bodov, čiar, povrchov a objemov. Samotná knižnica
nechápe značku ako materiál, okrajovú podmienku ani fyzikálnu jednotku.

Povrch musí byť **uzavretý a konformný**. Trojuholníky sa môžu stretávať v
spoločnom vrchole alebo pozdĺž celej spoločnej hrany. Priesečník, medzera alebo
vrchol ležiaci vnútri hrany iného trojuholníka bez zodpovedajúceho rozdelenia
netvoria konformnú hranicu. Aj explicitné čiarové väzby na povrchu potrebujú
zodpovedajúce prepojenie povrchu. Odporúča sa jednotná orientácia povrchu.

Treba rozlišovať medzi požiadavkami knižnice na vstup a postupom v aplikácii.
Voľba **Overiť celistvosť povrchu** sa v aplikácii môže pokúsiť rozdeliť
pretínajúce sa prvky ešte pred volaním generátora. Toto predspracovanie patrí do
`range-model-lib`; samotný `RTetraMesher` ho nevykonáva.

### 1.2 Tetraédre a geometrické miery

Lineárny tetraéder má polohy štyroch vrcholov `a`, `b`, `c` a `d`. Definujme

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Generátor zoradí výstupné vrcholy tak, aby `D > 0`. Nulový determinant znamená
plochý tetraéder; záporný determinant znamená obrátené poradie vrcholov.
Numerická diagnostika odmieta aj nekonečné či nedefinované objemy.

Šesť dĺžok hrán je `l_ij = |x_j - x_i|`. Dve miery tvaru, ktoré generátor
používa, sa nesmú zamieňať:

| Miera | Definícia | Pravidelný tetraéder |
|---|---|---|
| Pomer polomer/hrana `q_R` | Polomer opísanej gule `R` delený najkratšou hranou `l_min` | `sqrt(6)/4`, približne `0.6123724` |
| Pomer strán `q_A` | Najdlhšia hrana `l_max` delená najmenšou výškou `h_min` | `sqrt(3/2)`, približne `1.224745` |
| Minimálny dihedrálny uhol | Najmenší vnútorný uhol medzi dvoma stenami tetraédra | približne `70.52878 degrees` |

**Pomer polomer/hrana** riadi zjemňovanie. **Pomer strán** je vypisovaná
štatistika. Limit pomeru polomer/hrana `1.6` preto neznamená limit pomeru strán
`1.6`.

Ak `A_i` je plocha steny oproti vrcholu `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Stred opísanej gule `o = a + r` sa nájde z

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Pre jednotne orientované normály stien `n_i` a `n_j` možno vnútorný dihedrálny
uhol vyčísliť ako

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

s prevodom na stupne. Tento tvar zachováva malé uhly spoľahlivejšie ako
odčítanie takmer rovnakých hodnôt pri výpočte arkus kosínusu.

**Degenerovaný prvok** (sliver) môže mať hrany porovnateľných dĺžok, a napriek
tomu takmer nulový objem. Samotné dĺžky hrán alebo pomer polomer/hrana preto na
kontrolu kvality nestačia: skontrolujte aj dihedrálne uhly a počet takmer
plochých prvkov.

### 1.3 Počiatočná Delaunayova tetraedrizácia

`RDelaunayTetrahedralizer` vychádza zo vstupných bodov. Vyberie nedegenerovaný
počiatočný tetraéder a ostatné body vkladá prírastkovou konštrukciou
**Bowyer-Watson**:

1. Nájde nový bod v aktuálnej tetraedrizácii.
2. Nájde súvislú dutinu tetraédrov, ktorých opísané gule ho obsahujú.
3. Tieto tetraédre odstráni.
4. Spojí nový bod s trojuholníkovou hranicou dutiny.
5. Aktualizuje informácie o susedoch a polohe vrcholov.

Delaunayova tetraedrizácia spĺňa podmienku prázdnej gule: otvorená opísaná guľa
tetraédra neobsahuje žiadny iný vstupný bod. Je to užitočné východiskové
usporiadanie, ale nereprodukuje každý predpísaný povrchový trojuholník ani
nezaručuje dobrý minimálny dihedrálny uhol.

Body sa pred vkladaním zoradia pozdĺž krivky vypĺňajúcej priestor, aby po sebe
idúce polohy boli spravidla blízko seba. Duplicitné súradnice zistené pri
vkladaní sa priradia existujúcemu aktívnemu vrcholu. Nie je to všeobecné
zlučovanie blízkych uzlov ani oprava povrchu. Priame výstupné dáta môžu
obsahovať nepoužité duplicitné vstupné položky, pretože pozície vstupných uzlov
v zozname uzlov sa zachovávajú.

Vonkajšok konvexného obalu predstavujú **fiktívne tetraédre** s vrcholom v
nekonečne. Poskytujú explicitný vonkajšok na hľadanie polohy bodov a neskoršiu
klasifikáciu oblastí; nikdy sa neexportujú ako konečné prvky.

### 1.4 Robustné predikáty a geometrická tolerancia

Topologické rozhodnutia riadia dva predikáty:

| Predikát | Rozhodnutie |
|---|---|
| `orient3d(a,b,c,d)` | Na ktorej strane roviny prechádzajúcej tromi bodmi leží štvrtý bod |
| `inSphere(a,b,c,d,p)` | Či `p` leží vnútri, mimo alebo na opísanej guli kladne orientovaného tetraédra |

`RGeometricPredicates` najprv vyčísli výraz v pohyblivej rádovej čiarke spolu s
odhadom chyby. Neisté znamienko sa vyčísli znova pomocou rozvojov čísel v
pohyblivej rádovej čiarke. Presne kosférické konfigurácie rieši deterministická
symbolická perturbácia založená na poradí bodov, nie fyzický posun uzlov.

Tieto predikáty chránia rozhodnutia o znamienku. Súradnice, stredy opísaných
gulí, vyhladené polohy a väčšina hodnôt kvality sú stále veličiny v pohyblivej
rádovej čiarke. Presné predikáty nerobia presnou celú zostrojenú geometriu ani
nezaručujú, že sa dá obnoviť každý vstup s väzbami.

Bezrozmerná **tolerancia koplanarity** má inú úlohu. Susedné povrchové
trojuholníky s rovnakou značkou môžu patriť do jednej fazety, ak ich normály
spĺňajú uhlový test

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

a trojuholníky ležia na opačných stranách svojej spoločnej hrany. Sieť používa
aj škálované tolerancie orientácie, aby v blízkosti roviny nevznikali numericky
ploché bunky. Táto voľba nie je absolútna vzdialenosť na zlučovanie ľubovoľných
blízkych povrchov ani na uzatváranie otvorov.

### 1.5 Obnova hranice a rovinné fazety

V počiatočnej Delaunayovej sieti môžu chýbať predpísané hrany alebo
trojuholníky. Obnova hranice ich urobí súčasťou tetraedrickej siete.

Pracovná hranica obsahuje **podúsečky** a **podsteny**. Podúsečka je hrana,
ktorá sa nesmie preklopením odstrániť: explicitná čiara, okraj skupiny povrchov,
ostrá hrana alebo iná hrana oddeľujúca fazety. Podstena je trojuholník aktuálnej
triangulácie hranice.

Susedné koplanárne trojuholníky s rovnakou značkou, ktoré neoddeľuje podúsečka,
tvoria **fazetu**. Obrys fazety je predpísaný; jej vnútorné uhlopriečky sa môžu
meniť. Rovinný povrch preto môže mať po generovaní iné usporiadanie
trojuholníkov, hoci jeho tvar a skupina povrchu zostanú zachované.

Chýbajúce podúsečky sa riešia pred chýbajúcimi podstenami. Obnova môže:

- prevziať zlučiteľnú uhlopriečku alebo overenú trianguláciu rovinnej časti,
  ktorá už v objemovej sieti existuje;
- rozdeliť úsečku s väzbou;
- vložiť uzol na fazetu a nahradiť jej lokálnu povrchovú trianguláciu;
- zopakovať neúspešné umiestnenie do stredu opísanej gule v ťažisku
  trojuholníka.

Náhrada rovinnej časti sa pred potvrdením skontroluje vrátane jej hranice, hrán
s väzbou, množiny vrcholov, plochy, orientácie a značky povrchu. Predíde sa tak
vynucovaniu jednej voľby rovinných uhlopriečok opakovaným delením.

Vložený bod nahradí objemovú dutinu, ktorej hranica je z tohto bodu viditeľná.
Obnovené hraničné podsteny dutiny blokujú, ak sa samy výslovne nenahrádzajú.
Zjemňovanie tak neprekročí už obnovenú stenu ani rozhranie materiálov.

Obnova má poistky na dĺžku a množstvo práce. Súčasná minimálna mierka delenia
vychádza z uhlopriečky ohraničujúceho kvádra modelu `L_model`:

```
l_split = 1e-8 * L_model
```

Prvok s väzbou môže túto hranicu dosiahnuť opakovaným delením pri obnove aj
vtedy, keď má pôvodný povrch oveľa väčšie trojuholníky. Zlyhanie v tejto mierke
je zlyhaním obnovy, nie dôkazom, že sa vstupné trojuholníky pretínajú.

### 1.6 Odstránenie vonkajška a klasifikácia oblastí

Po obnove pôsobia trojuholníky v grafe susednosti tetraédrov ako prekážky.
Klasifikácia sa najprv šíri z fiktívnych tetraédrov bez prekročenia týchto
prekážok. Všetky konečné bunky, ktoré takto dosiahne, sú mimo oblasti a z
exportovanej siete sa vylúčia.

Každá zostávajúca súvislá množina tetraédrov sa stane **oblasťou**. To umožňuje
samostatné telesá a konformné vnútorné rozhrania materiálov.

Uzavretý vnútorný plášť nie je automaticky prázdna dutina. Oddeľuje ďalšiu
ohraničenú oblasť, ktorá sa tiež sieťuje. Priechodný otvor spojený s vonkajškom
je iný prípad: jeho prázdny priestor je dosiahnuteľný šírením z vonkajška.
`RTetraMeshData` nemá explicitný vstup na označenie otvorov, ktorým by sa dala
odstrániť ľubovoľná uzavretá oblasť. Pri modelovaní vnorených plášťov
skontrolujte, ktoré oblasti zostali.

### 1.7 Zjemňovanie: veľkosť, tvar a narušenie

So zapnutou voľbou **Kvalitná sieť** zaradí `RTetraMeshRefiner` nevyhovujúce
bunky do prioritného frontu. Porušenia veľkosti sa riešia pred porušeniami
tvaru.

Tetraéder možno označiť na zjemnenie, ak nevyhovie ktorémukoľvek aktívnemu
kritériu:

```
V > V_max                          kritérium maximálneho objemu
R / l_min > q_max                  kritérium polomer/hrana
theta_min,free < theta_requested    kritérium dihedrálneho uhla
R > 0.75 * h                       kritérium funkcie veľkosti siete
```

`h` je priemer kladných hodnôt veľkosti siete vo vrcholových uzloch bunky.
Veľkosti pre nové uzly sa interpolujú z existujúcich informácií o sieti. Ak je
aktívny maximálny objem aj funkcia veľkosti, bunku môžu ako príliš veľkú označiť
obe.

Funkcia veľkosti je požadovaná lokálna mierka, nie prísľub, že každá hrana bude
ležať medzi minimálnou a maximálnou dĺžkou hrany zadanou v rozhraní. Samotný
test bunky používa polomer opísanej gule. Pre porovnanie, pravidelný tetraéder s
dĺžkou hrany `a` má

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Zjemňovanie navrhne stred opísanej gule. Ak by jeho dosiahnutie alebo vloženie
narušilo hranu alebo stenu s väzbou, zváži sa namiesto toho rozdelenie tohto
hraničného prvku. Vkladanie podlieha aj kontrolám minimálneho rozstupu a ochrany
geometrických prvkov. Po prijatom vložení nasleduje lokálna oprava a
novovzniknuté zlé bunky sa vrátia do frontu.

Dvojica predpísaných stien určuje dihedrálny uhol medzi nimi. Pri kontrole
požadovaného minimálneho dihedrálneho uhla generátor oddeľuje takéto
**geometricky viazané** uhly od voľných uhlov. Delením sa nedá odstrániť uhol
vnútený vstupným povrchom bez toho, aby sa tento povrch zmenil.

Zjemňovanie ohraničuje počet prechodov, limity opakovaní, minimálne dĺžky,
poistky rozstupu a limity počtu uzlov. Môže vrátiť platnú sieť, ktorá stále
nespĺňa ciele kvality alebo veľkosti. O tom, či sa ciele dosiahli, hovoria
upozornenie a konečné počty, nie samotné úspešné dokončenie.

### 1.8 Ohraničená lokálna optimalizácia

`RTetraMeshOptimizer` vykoná po klasifikácii počiatočnú opravu. Pri zapnutom
kvalitnom sieťovaní vykoná po zjemnení aj záverečnú optimalizáciu. Opravy sú
lokálne operácie vrátane preklápania stien a hrán, premiestnenia vhodných
pridaných vnútorných vrcholov a ohraničených pokusov o výmenu časti siete alebo
umiestnenie bodu pri problematických bunkách.

Optimalizátor kontroluje pri navrhnutých náhradách kladný objem, prepojenie,
konzistentnosť oblastí, predpísané steny a hrany a prijateľnosť kvality.
Hraničné vrcholy sa vyhladzovaním neposúvajú mimo svojho povrchu. Pôvodné
vstupné vrcholy sa operáciami premiestnenia pridaných vnútorných vrcholov
nepremiestňujú.

Hodnotenie kvality zahŕňa stredný pomer

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 cez šesť hrán )
```

ktorý má pre pravidelný tetraéder hodnotu `1` a blíži sa k `0`, keď sa bunka
splošťuje. Posudzuje sa spolu s mierami polomer/hrana a dihedrálnych uhlov podľa
pravidiel prijatia pre jednotlivé fázy.

Generátor nesľubuje globálne optimum ani ukončenie až pri dokonalej kvalite.
Usporiadané prechody, návštevy častí siete a pokusy o umiestnenie majú konečné
limity. Správa o dosiahnutom limite frontu opisuje limit práce; neznamená
neplatný prvok ani zlyhanie obnovy hranice.

### 1.9 Lineárny a kvadratický výstup

Geometrická sieť sa generuje zo štvoruzlových tetraédrov. Pri výstupe
**Kvadratické (druhý rád)** sa potom do stredu každej jedinečnej hrany pridá
jeden uzol, ktorý zdieľajú všetky prvky pri tejto hrane:

| Entita | Lineárna | Kvadratická |
|---|---|---|
| Hrana | 2 vrcholové uzly | 2 vrcholové uzly a 1 uzol v strede hrany |
| Trojuholník | 3 vrcholové uzly | 3 vrcholové uzly a 3 uzly v strede hrán |
| Tetraéder | 4 vrcholové uzly | 4 vrcholové uzly a 6 uzlov v strede hrán |

Pre barycentrické súradnice tetraédra `L_0` až `L_3` sú štandardné kvadratické
tvarové funkcie týchto uzlov

```
N_i  = L_i * (2 * L_i - 1)     vrchol i
N_ij = 4 * L_i * L_j           hrana i-j
```

Stredové uzly zostávajú na priamych hranách. Voľba druhého rádu nepremietne
fazetovú hranicu na zakrivený povrch CAD, nezlepší tvar lineárnych buniek ani
nevykoná ďalšie zjemnenie. Štatistika kvality používa geometriu vrcholových
uzlov; pridané stredové uzly sa počítajú osobitne.

Kvadratický výstup tiež neznamená, že tieto typy prvkov podporuje každý
fyzikálny riešič. Pred výberom rádu pre analýzu si pozrite príslušný manuál
úlohy.

### 1.10 Rekonštrukcia a prenos výsledkov

Voľba **Znovu vygenerovať sieť (zachovať existujúce uzly)** poskytne existujúce
tetraédre ako dodatočnú informáciu o oblastiach a ich rozhraniach. Steny
oddeľujúce rôzne značky zdrojových objemov sa obnovia, aj keď tam model nemá
explicitné povrchové trojuholníky.

Rekonštrukcia aj tak začína novou tetraedrizáciou vstupných vrcholových uzlov.
Nezachová každý starý prvok, každú starú stenu ani staré čísla prvkov. Výstupné
oblasti sa k značkám zdrojových objemov priraďujú vzorkovaním zdrojových
tetraédrov. Po zložitom presieťovaní skontrolujte priradenie oblastí a
materiálov.

Na úrovni aplikácie sa vstup druhého rádu pred generovaním zredukuje na
geometriu vrcholových uzlov. Ak sa požaduje výstup druhého rádu, vytvoria sa
nové stredové uzly. Pri priamom volaní knižnice si zodpovedajúci prevod vstupu
musí zabezpečiť volajúci.

Voľbu **Ponechať vypočítané výsledky** zabezpečuje `RMeshResultsInterpolator` v
`range-model-lib`. Uzlové premenné sa prenášajú interpoláciou na prvku; prvkové
premenné preberajú hodnoty z nájdených zdrojových prvkov zodpovedajúceho druhu.
Ak nová poloha leží mimo starej siete, možno použiť informáciu o najbližšom
prvku.

Tento prenos nie je nové riešenie ani konzervatívna projekcia hmotnosti, energie
alebo síl. Pred prijatím výsledkov na novej sieti skontrolujte bilancie a úlohu
znova vyriešte.

---

## 2. Grafické používateľské rozhranie

Príkazom `Geometria` -> `Objem` -> `Generovať tetrahedrónovú sieť` otvorte
dialóg **Generovať 3D sieť**. Stručnejší opis akcie je v dokumente [Generovať
tetrahedrónovú
sieť](../../actions/sk/action_geometry-volume_generate_tetrahedra.md).

Na generovanie geometrie nie je potrebný materiál ani typ úlohy. Potrebné sú až
neskôr pre analýzu, ktorá ju používa.

### 2.1 Rád a kontroly geometrie

| Ovládací prvok | Význam pre generátor Range |
|---|---|
| Rád prvkov | Lineárny alebo kvadratický výstup; predvolí sa rád existujúcej objemovej siete |
| Overiť celistvosť povrchu | Pokus o rozdelenie priesečníkov pred generovaním; pri modeli bez objemov je predvolene zapnutý |
| Znovu vygenerovať sieť (zachovať existujúce uzly) | Použije existujúce tetraedrické oblasti a rozhrania; dostupné, ak už objemy existujú |
| Ponechať vypočítané výsledky | Interpoluje existujúce premenné na novú sieť; dostupné, ak premenné existujú |

Aplikácia sieťuje pracovnú kópiu. Vygenerovaný model sa vráti do relácie po
úspešnom generovaní a konsolidácii. Verziu modelu spred generovania uloží úloha
sieťovania v aplikácii.

Spracovanie celistvosti povrchu nenahrádza kontrolu geometrie. Aj povrch bez
priesečníkov môže mať medzeru, visiaci uzol, nezlučiteľné rozhrania alebo prvky,
ktoré obnova nedokáže vyriešiť.

### 2.2 Nastavenia kvality

| Ovládací prvok | Význam |
|---|---|
| Kvalitná sieť | Zapne zjemňovanie podľa veľkosti a kvality a záverečnú optimalizáciu; obnova hranice a počiatočná oprava prebehnú aj pri vypnutej voľbe |
| Maximálny objem prvku | Kladná požadovaná horná hranica objemu; `0` toto kritérium vypne |
| Vygenerovať funkciu veľkosti siete | Vytvorí priestorovo premennú požadovanú mierku z existujúcej premennej výsledkov |
| Zdrojová premenná | Výsledok, ktorého priestorový gradient riadi pole veľkosti, vrátane zmien smeru vektorových výsledkov |
| Minimálna dĺžka hrany | Dolná požadovaná hodnota poľa veľkosti, priradená miestam s veľkou zmenou |
| Maximálna dĺžka hrany | Horná požadovaná hodnota poľa veľkosti, priradená miestam s malou zmenou |

Nastavenia poľa veľkosti vyžadujú existujúcu premennú a používajú sa, iba ak sú
zapnuté obe voľby **Kvalitná sieť** a **Vygenerovať funkciu veľkosti siete**.
Funkcia veľkosti sa nevytvorí samotným opätovným otvorením dialógu: je to
výslovná voľba. Zvoľte kladné dĺžky, pričom minimum nesmie byť väčšie ako
maximum. Pole veľkosti sleduje **zmenu na jednotku vzdialenosti**, nie hodnotu
ani veľkosť vybraného výsledku. Pre každý prvok je ukazovateľom najväčšia
smerová zmena medzi dvojicou uzlov

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

kde je v čitateli pri vektorových výsledkoch euklidovská norma rozdielov
zložiek. Rýchlostné pole, ktoré mení smer, preto môže vyžiadať zjemnenie aj pri
konštantnej veľkosti rýchlosti. Prvkové výsledky sa najprv interpolujú do uzlov.
Každý uzol dostane najväčší ukazovateľ zo svojich priľahlých prvkov.

Nulové gradienty a gradienty neprevyšujúce `0.001`-násobok najsilnejšieho
gradientu použijú hodnotu **Maximálna dĺžka hrany**. Rozdiely na úrovni
zaokrúhľovacej chyby sa ignorujú. Silnejšie gradienty znižujú požadovanú veľkosť
smerom k hodnote **Minimálna dĺžka hrany**; dialóg dosiahne nasýtenie pri
polovici najsilnejšieho gradientu. Porovnanie je relatívne v rámci vybraného
poľa, nie absolútny prah v jednotkách teploty, tlaku alebo inej premennej.
Rovnomerný nenulový gradient vyžaduje rovnomernú veľkosť. Konštantné pole
vyžaduje všade najväčšiu veľkosť.

Pole veľkosti neodstraňuje existujúce uzly ani nevypína ostatné kritériá
zjemňovania. Aby malý globálny limit objemu nevynucoval zjemnenie v plochých
oblastiach, nastavte **Maximálny objem prvku** na `0` alebo zvoľte primerane
hrubý limit a **Maximálna dĺžka hrany** nastavte na požadovanú hrubú mierku.
Lokálne zjemnenie si môžu stále vyžiadať požiadavky na kvalitu prvkov a obnova
hranice.

Súčasné predvolené hodnoty aplikácie zahŕňajú limit polomer/hrana `1.6`,
maximálny objem `0.1 m^3`, lineárne prvky a zapnuté kvalitné sieťovanie.
Aplikácia odovzdáva generátoru Range cieľový minimálny dihedrálny uhol **10
stupňov**. Pomer polomer/hrana, cieľ dihedrálneho uhla, tolerancia a limit počtu
uzlov knižnice nemajú v tomto dialógu samostatné ovládacie prvky. Časť 6
rozlišuje predvolené hodnoty knižnice a nastavenia aplikácie.

### 2.3 Jednotky a mierka modelu

Aplikácia označuje objem v `m^3` a dĺžky poľa veľkosti v `m`. Pred nastavením
ktorejkoľvek z hodnôt sa uistite, že importované súradnice používajú zamýšľanú
mierku. Model importovaný tisíckrát väčší má objemy miliardkrát väčšie.

Samotná knižnica nepriraďuje žiadnu sústavu jednotiek. Ak jej súradnice
používajú jednotku dĺžky `U`, veľkosti siete používajú `U` a limity objemu
`U^3`. Uhly sú v stupňoch a pomery tvaru sú bezrozmerné.

Pri približne rovnomernom trojrozmernom zjemnení môže polovičná mierka dĺžky
vyžadovať zhruba osemkrát viac buniek. Detaily hranice, opravy kvality a väzby
môžu tento odhad výrazne zmeniť.

---

## 3. Tutoriál - sieť jednotkovej kocky

Tento príklad oddeľuje kontrolu siete od akéhokoľvek fyzikálneho riešenia.
Použite čisto povrchovú kocku od `(0,0,0)` po `(1,1,1)` v metroch so šiestimi
uzavretými stenami. Triangulovaná verzia má osem vrcholov a dvanásť
trojuholníkov. Časť 6.2 obsahuje úplný príklad použitia knižnice presne pre túto
geometriu.

Analytické kontroly sú

```
Objem oblasti    = 1 m^3
Vonkajšia plocha = 6 m^2
```

### Krok 1 - skontrolujte povrch

Vytvorte alebo importujte uzavretú kocku, overte jej rozmery a skontrolujte
otvorené hrany, duplicitné steny a nekonzistentné prepojenie. Povrch, ktorý iba
vyzerá v zobrazení uzavretý, môže stále obsahovať rôzne uzly na zdanlivo
rovnakom mieste.

Pred zmenou siete model uložte. Skupiny povrchov zachovajte, ak majú jednotlivé
steny neskôr dostať rôzne okrajové podmienky.

### Krok 2 - zvoľte generátor a miernu veľkosť

Otvorte **Generovať 3D sieť** a nastavte:

| Nastavenie | Hodnota |
|---|---|
| Generátor siete | Range |
| Rád prvkov | Lineárne (prvý rád) |
| Overiť celistvosť povrchu | Zapnuté |
| Znovu vygenerovať sieť (zachovať existujúce uzly) | Vypnuté pre tento čisto povrchový model |
| Ponechať vypočítané výsledky | Vypnuté; príklad nemá premenné riešenia |
| Kvalitná sieť | Zapnuté |
| Maximálny objem prvku | `0.01 m^3` |
| Vygenerovať funkciu veľkosti siete | Vypnuté |

Kliknite na **OK**. Generátor obnoví povrch, klasifikuje uzavretú oblasť, zjemní
bunky a optimalizuje sieť.

### Krok 3 - pred riešením si prečítajte výsledok

Overte, že vznikol jeden objem a že neboli hlásené neplatné prvky. Súčet objemov
tetraédrov má byť `1 m^3` a vonkajšia plocha má zostať `6 m^2` s numerickou
presnosťou.

Ak každý prvok spĺňa `V <= 0.01 m^3`, na vyplnenie tejto kocky treba aspoň 100
tetraédrov. Je to dolná hranica, nie predpoveď presného počtu buniek: kritériá
tvaru môžu vyžadovať viac buniek a upozornenie môže signalizovať nesplnený cieľ
veľkosti.

Skontrolujte rozsahy kvality, histogramy a počítadlá upozornení. Správa o
úspešnom dokončení generovania kontrolu týchto hodnôt nenahrádza.

### Krok 4 - zjemnite a porovnajte

Zopakujte postup s `Maximálny objem prvku = 0.00125 m^3` a uchovajte si kópiu
prvej siete. Cieľový objem sa tým delí ôsmimi a mierka dĺžky pravidelného
tetraédra sa zmenší približne na polovicu.

Obe siete majú predstavovať tú istú kocku a zachovať jej skupiny povrchov. Ich
počty uzlov, počty prvkov ani vnútorné uhlopriečky nemusia byť v pevnom pomere.
Ak je priradená fyzikálna úloha, porovnajte na oboch sieťach aj vhodný výsledok;
samotná geometrická platnosť nedokazuje konvergenciu riešenia.

### Krok 5 - porovnajte kvadratický výstup

Vygenerujte prvú sieť znova s voľbou **Kvadratické (druhý rád)**. Pri inak
rovnakých nastaveniach generovania záverečný prevod pridá k lineárnej topológii
zdieľané stredové uzly. Miery kvality vrcholových uzlov nezlepší. Skontrolujte
samostatný počet stredových uzlov a pred spustením overte, že zvolený fyzikálny
riešič prijíma kvadratické prvky.

---

## 4. Kontrola siete

### 4.1 Geometria, topológia a skupiny

Skôr než sa na vygenerovanú sieť spoľahnete, skontrolujte:

- Existujú očakávané oblasti; žiadna uzavretá oblasť nebola omylom považovaná za
  dutinu.
- Vnútorné rozhrania oddeľujú zamýšľané skupiny objemov.
- Plocha vonkajšieho povrchu a celkový uzavretý objem zodpovedajú zamýšľanému
  modelu.
- Značky povrchov, čiar a bodov stále zodpovedajú zamýšľaným skupinám a
  podmienkam aplikácie.
- Počet neplatných prvkov je nula a každý exportovaný tetraéder má kladný
  orientovaný objem.

V uzavretej sieti patrí vonkajšia trojuholníková stena jednému tetraédru. Bežná
vnútorná stena patrí dvom tetraédrom. Pri `T` tetraédroch a `F_ext` vonkajších
stenách spĺňa počet jedinečných trojuholníkových stien vzťah

```
F = (4 * T + F_ext) / 2
```

pre konformnú varietnú (manifold) tetraedrickú sieť. Aj trojuholníky vnútorných
rozhraní materiálov zdieľajú dva tetraédre; nie sú to vonkajšie steny.

### 4.2 Štatistika a vzorky histogramov

Podrobný výpis generovania obsahuje zarovnané tabuľky v štýle Range so vstupnými
a výstupnými počtami, minimami a maximami kvality a histogramami.

| Tabuľka alebo pole | Výklad |
|---|---|
| Vstupné uzly a povrchové trojuholníky | Dáta odovzdané generátoru, pred pridaním uzlov |
| Vstupné hrany s väzbou | Explicitné úsečky a úsečky odvodené z geometrie po inicializácii hranice; nie iba pôvodne nakreslené čiarové prvky |
| Označenia otvorov | Nula, pretože vstupný typ nemá explicitný zoznam označení otvorov |
| Vygenerované uzly | Vrcholové uzly a pri kvadratickom výstupe aj ďalšie stredové uzly |
| Steny vonkajšej hranice | Steny susediace iba s jedným exportovaným tetraédrom |
| Steny na vstupných fazetách | Obnovené trojuholníky hranice a rozhraní |
| Pridané uzly na fazetách/úsečkách/vnútri | Kde boli vložené Steinerove uzly |
| Stredové uzly | Uzly pridané záverečným kvadratickým prevodom, oddelene od zjemňovania |
| Minimálne vstupné uhly | Uhly v pôvodných vstupných trojuholníkoch a medzi susednými vstupnými fazetami, nie uhly výstupných buniek |

Histogram pomeru strán má **jednu vzorku na platný tetraéder**. Histogramy uhlov
stien majú **dvanásť vzoriek na platný tetraéder**, po tri pre každú z jeho
štyroch stien. Histogramy dihedrálnych uhlov majú **šesť vzoriek na platný
tetraéder**. Vnútorná stena prispieva cez obe priľahlé bunky; histogram uhlov
stien nie je histogramom jedinečných hraničných trojuholníkov.

Triedy histogramov sú:

- Pomer strán: prahy `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, potom
  neohraničená horná trieda. Presná hodnota prahu patrí do nižšej triedy.
- Uhly stien: triedy po desiatich stupňoch od `0` do `180 degrees`.
- Dihedrálne uhly: `0-5`, `5-10`, triedy po desiatich stupňoch po `70-80`,
  `80-110`, triedy po desiatich stupňoch po `160-170`, potom `170-175` a
  `175-180 degrees`.

Neplatné bunky sa počítajú osobitne a do výpočtu rozsahov a histogramov
nevstupujú. Nízky počet v histograme nesmie zakryť nenulový počet neplatných
prvkov.

### 4.3 Upozornenia na kvalitu

Záverečný súhrn väzieb hovorí viac ako jediný minimálny uhol:

| Počítadlo | Význam |
|---|---|
| Polomer/hrana | Bunky prekračujúce aktívny cieľ polomer/hrana |
| Dihedrálny uhol | Bunky s uhlom pod cieľom, ktorý nie je medzi dvoma predpísanými stenami |
| Objem/veľkosť | Bunky nespĺňajúce aktívne kritérium objemu alebo polomeru opísanej gule a funkcie veľkosti |
| Takmer ploché | Bunky s `6*V/l_max^3 < 1e-12` |
| Neplatné | Bunky s neplatným prepojením, nekladným alebo nekonečným objemom |
| Geometricky viazané uhly | Bunky s uhlom pod cieľom medzi predpísanými stenami |

Hodnota `p95` pomeru polomer/hrana je empirický 95. percentil hodnôt
polomer/hrana buniek. Nie je to percentil pomeru strán. Skontrolujte rozdelenie
aj jeho najhoršie bunky; dobrý percentil môže existovať popri niekoľkých veľmi
zlých prvkoch.

Výpis uhlov pod jeden stupeň rozlišuje dvojice vnútorných/voľných stien a
dvojice predpísaných stien. Bunka sa môže objaviť v oboch kategóriách, preto sa
tieto počty nesmú jednoducho sčítať ako disjunktné množiny.

**Upozornenie aplikácie na degenerované prvky** je ďalšia, samostatná kontrola
založená na pomeroch vzdialeností uzlov. Môže označiť povrchové aj objemové
prvky. Nie je totožná s testom minimálneho dihedrálneho uhla ani s testom takmer
plochých prvkov v generátore.

### 4.4 Priebeh, profilovanie a diagnostický export

Popisy priebehu rozlišujú prípravu, obnovu hranice, zjemňovanie, opravu,
optimalizáciu, kvadratický prevod a diagnostiku. Percentá opisujú aktuálne
meraný zoznam práce, nie podiel celkového času ani odhad zostávajúceho času.
Adaptívna práca môže narásť, keď delenie vytvorí ďalšie bunky.

Záznam obsahuje aj časy jednotlivých fáz a počítadlá práce, napríklad
vyhodnotenia kvality, zásahy vyrovnávacej pamäte, prehľadávania okolia vrcholov,
návštevy častí siete a dosiahnuté limity. Pomáhajú zistiť, či dlhý beh trávi čas
obnovou geometrie, pridávaním uzlov alebo pokusmi o lokálnu opravu kvality.

Pri priamom volaní knižnice možno nastavením `qualityReportPath` vyžiadať
diagnostickú správu vo formáte JSON. Obsahuje súhrn kvality a až 50 najhorších
buniek, ich susedov, väzby a informácie o pokusoch o opravu. Táto voľba nemá v
dialógu **Generovať 3D sieť** samostatný ovládací prvok.

### 4.5 Konvergencia fyzikálneho výsledku podľa siete

Geometricky platná sieť je nevyhnutná, ale nezaručuje presné riešenie metódou
konečných prvkov. Zopakujte analýzu na jemnejšej sieti a porovnajte veličinu, na
ktorej záleží: posunutie, tepelný tok, tlakovú stratu, reakčnú silu alebo inú
významnú veličinu.

Funkcia veľkosti riadená výsledkom používa rozdiely existujúcej premennej na
vyžiadanie väčšieho detailu. Nie je to overený odhad chyby. Preinterpolovanie
starých výsledkov na jemnejšiu sieť bez nového riešenia nie je štúdiou
konvergencie.

---

## 5. Obmedzenia a riešenie problémov

### 5.1 Geometrické a numerické obmedzenia

- **Iba po častiach rovinná geometria.** Zjemňovanie povrchu sleduje dodanú
  trianguláciu. Zakrivenie CAD sa zo súboru STL ani vkladaním stredových uzlov
  neobnoví.
- **Vyžaduje sa konformný vstup.** Knižnica nevykonáva ľubovoľné opravy CAD,
  booleovské zjednotenia, uzatváranie medzier ani opravu priesečníkov.
  Predspracovanie v aplikácii je samostatný, ohraničený pokus o zlepšenie
  vstupu.
- **Bez explicitných označení otvorov.** Sieťuje sa každá ohraničená oblasť,
  ktorá zostane po klasifikácii vonkajška. Vnorené plášte samy osebe nevyžadujú
  prázdnu uzavretú dutinu.
- **Bez všeobecnej záruky kvality.** Ostré uhly, úzke prvky a chránené väzby
  môžu zabrániť dosiahnutiu požadovaných cieľov polomer/hrana, uhla alebo
  veľkosti.
- **Ohraničená práca.** Limity uzlov, prechodov, rozstupu a častí siete bránia
  nekonečnej oprave; môžu ponechať porušenia kvality alebo ukončiť obnovu
  hranice chybou.
- **Tetraedrické objemové siete.** Generátor nevytvára hexaedrické mriežky,
  prizmatické hraničné vrstvy, vážené Delaunayove siete ani siete so smerovo
  anizotropným poľom veľkosti.
- **Rekonštrukcia mení prepojenie.** Zachováva geometriu vstupných vrcholových
  uzlov a používa staré oblasti, ale nesľubuje zachovanie starých čísel prvkov
  ani každej starej uhlopriečky.
- **Prenos výsledkov vyžaduje overenie.** Interpolácia nie je konzervatívne
  premapovanie ani riešenie rovnováhy.

### 5.2 Výklad bežných výsledkov

| Výsledok | Kontrola alebo ďalší krok |
|---|---|
| Trojuholníky neuzatvárajú žiadny objem | Skontrolujte medzery, neprepojené spoje a chýbajúce steny; vizuálne uzavretý plášť môže byť topologicky otvorený |
| Hraničnú hranu alebo trojuholník nemožno rozdeliť | Prečítajte si uvedený dôvod odmietnutia, identifikátory uzlov, presné súradnice a minimálnu mierku delenia; pred zmenou tolerancií preskúmajte dané miesto |
| Nenašli sa priesečníky trojuholníkov, ale obnova zlyhala | Skontrolujte konformnosť, veľkosť detailov a numerické limity obnovy; kontrola priesečníkov nie je úplným testom sieťovateľnosti |
| Poistky zjemňovania odmietli vloženia | Skontrolujte úzke prvky a viazané uhly; vynútenie ďalších vložení nie je automaticky správnym riešením |
| Dosiahnutý limit frontu alebo uzlov | Zistite, ktoré ciele zostali nesplnené a či je opodstatnená ďalšia práca alebo zmena geometrie |
| Neočakávaná oblasť navyše vnútri plášťa | Overte rozdiel medzi uzavretou oblasťou materiálu a požadovanou dutinou |
| Viac uzlov po zmene iba rádu prvkov | Skontrolujte počet stredových uzlov; kvadratický prevod pridá interpolačné uzly bez ďalšieho lineárneho zjemnenia |
| Výsledky na novej sieti sa po opätovnom riešení zmenili | Porovnajte osobitne chybu interpolácie, chybu diskretizácie a konvergenciu fyzikálneho riešenia |

Toleranciu koplanarity nezväčšujte naslepo len preto, aby zlyhávajúci prípad
prešiel. Mení geometrickú klasifikáciu a môže zmazať rozdiely, ktoré model
potrebuje. Podobne samotné zmenšenie minimálnej mierky delenia môže predĺžiť
opakované delenie bez toho, aby sa chýbajúca väzba obnovila.

---

## 6. Rozhranie knižnice

### 6.1 Triedy, predvolené hodnoty a rozsah volieb

`range-element-lib` závisí od `range-base-lib` a Qt a pracuje s jednoduchými
dátami siete. Nezávisí od `RModel` ani od relácie aplikácie. Prevod z modelu
aplikácie a späť patrí triede `RModelTetraMesh` v `range-model-lib`.

| Trieda | Zodpovednosť |
|---|---|
| `RTetraMesher` | Celý postup generovania |
| `RTetraMeshData` | Uzly, hrany, trojuholníky, tetraédre, značky a susedia |
| `RTetraMeshOptions` | Nastavenia generovania, zjemňovania a výpisov |
| `RGeometricPredicates` | Robustné znamienka orientácie a polohy voči guli |
| `RDelaunayTetrahedralizer` | Počiatočná tetraedrizácia bodov |
| `RTetraMesh` | Hľadanie polohy bodov, dutiny, prepojenie a lokálne náhrady |
| `RBoundaryRecovery` | Predpísané úsečky/fazety a klasifikácia oblastí |
| `RTetraMeshRefiner` | Zjemňovanie podľa veľkosti/tvaru a poistky vkladania |
| `RTetraMeshOptimizer` | Ohraničená oprava a zlepšovanie kvality |
| `RTetraMeshQuality` | Hodnotenie kvality a diagnostika väzieb |
| `RTetraMeshStatistics` | Počty, rozsahy a histogramy pre podrobný výpis |

Toto sú **priame predvolené hodnoty knižnice**, nie kópia všetkých nastavení
aplikácie:

| Metóda `RTetraMeshOptions` | Predvolená hodnota | Význam |
|---|---|---|
| `setVerbose(bool)` | `false` | Podrobná štatistika a výpis profilovania |
| `setReconstruct(bool)` | `false` | Použiť zdrojové tetraédre pre oblasti/rozhrania |
| `setQualityMesh(bool)` | `true` | Zjemňovanie a záverečná optimalizácia |
| `setRadiusEdgeRatio(double)` | `2.0` | Maximálny požadovaný `R/l_min`; nekladná hodnota tento test zjemňovania vypne |
| `setMinDihedralAngle(double)` | `0 degrees` | Explicitný cieľ minimálneho uhla pri zjemňovaní; zapínajú ho kladné hodnoty |
| `setVolumeConstraint(double)` | `0` | Cieľ maximálneho objemu; zapínajú ho kladné hodnoty |
| `setUseSizeFunction(bool)` | `false` | Použiť kladné veľkosti zadané vo vstupných uzloch |
| `setTolerance(double)` | `1e-8` | Relatívna tolerancia koplanarity |
| `setMaxSteinerNodes(unsigned int)` | `0` | Použiť interný predvolený limit, v súčasnosti 5 000 000 pridaných uzlov |
| `setElementOrder(int)` | `1` | Lineárny výstup; `2` vyžiada prevod so stredovými uzlami |
| `setQualityReportPath(string)` | prázdna | Voliteľný diagnostický súbor JSON |

Limity uzlov riadia množstvo práce, nie presný konečný počet uzlov. Rozdelenie
hranice môže vyžadovať viac ako jedno vloženie, kým sa limit zjemňovania znova
skontroluje; aj obnova a optimalizácia majú vlastné pravidlá ohraničenia práce.
Kvadratické stredové uzly sa pridávajú až potom a nepatria do Steinerovho limitu
zjemňovania. Počiatočná obnova hranice má vlastnú poistku, v súčasnosti menšiu z
hodnôt limitu uzlov a `100*N_input + 100000` pridaných uzlov.

### 6.2 Príklad - vygenerujte a skontrolujte jednotkovú kocku

Nasledujúci príklad v jazyku C++ používa rovnaké nastavenia ako prvá sieť
tutoriálu. Hlavičkové súbory a závislosti linkovania poskytuje cieľ CMake
`range-element-lib`. Väčšia aplikácia by mala ošetriť aj `RError` pri zlyhaní
generovania.

```cpp
#include <cmath>
#include <iostream>
#include <rel_tetra_mesher.h>

int main()
{
    RTetraMeshData input, output;
    const double nodes[8][3] = {
        {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
        {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
    };
    const int triangles[12][3] = {
        {0,2,1}, {0,3,2}, {4,5,6}, {4,6,7},
        {0,1,5}, {0,5,4}, {1,2,6}, {1,6,5},
        {2,3,7}, {2,7,6}, {3,0,4}, {3,4,7}
    };
    for (const auto &node : nodes)
    {
        input.addNode(node[0], node[1], node[2]);
    }
    for (const auto &triangle : triangles)
    {
        input.addTriangle(triangle[0], triangle[1], triangle[2], 0);
    }

    RTetraMeshOptions options;
    options.setVerbose(true);
    options.setQualityMesh(true);
    options.setRadiusEdgeRatio(1.6);
    options.setMinDihedralAngle(10.0);
    options.setVolumeConstraint(0.01);
    options.setTolerance(1e-10);
    options.setElementOrder(1);
    RTetraMesher::generate(input, options, output);

    double totalVolume = 0.0;
    for (size_t i = 0; i < output.getTetrahedra().size(); i++)
    {
        const double volume = output.findTetrahedronVolume(int(i));
        if (!(volume > 0.0) || !std::isfinite(volume))
        {
            return 1;
        }
        totalVolume += volume;
    }
    std::cout << "Tetrahedra: " << output.getTetrahedra().size()
              << ", total volume: " << totalVolume << '\n';
    return std::fabs(totalVolume - 1.0) < 1e-10 ? 0 : 1;
}
```

Exportované tetraédre nesú značky oblastí a indexy susedov. Chýbajúci sused je
`RTetraMeshData::noTetrahedron`. Kontrolujte vygenerované značky oblastí a
nespoliehajte sa na konkrétne poradie buniek ani na presný počet tetraédrov.

Pri kvadratických dátach zostáva prepojenie vrcholov v `nodeIDs`; ďalšie indexy
sú v `midNodeIDs`, prípadne v `midNodeID` pri hrane. Poradie hrán tetraédra je
`0-1, 1-2, 2-0, 0-3, 1-3, 2-3`; poradie hrán trojuholníka je `0-1, 1-2, 2-0`.
Stredové uzly nasledujú vo výstupnom zozname uzlov za vstupnými a Steinerovými
uzlami.

Pri priamom volaní s rekonštrukciou kvadratických dát treba najprv dodať
zodpovedajúci lineárny opis s vrcholovými uzlami. Obal v aplikácii tento prevod
vykonáva; odovzdanie každého stredového uzla ako nového samostatného vrcholu je
iný vstup sieťovania.
