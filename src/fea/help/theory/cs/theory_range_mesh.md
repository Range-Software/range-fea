# Generátor sítě Range - Teoretická příručka a uživatelská příručka

Tento dokument popisuje generátor čtyřstěnných sítí Range FEA,
`range-element-lib`: geometrii, kterou přijímá, algoritmy, jimiž ji vyplňuje
prvky, význam jeho nastavení kvality, grafické uživatelské rozhraní a
vypracovaný příklad síťování.

Generátor **Range** používá dialog **Generovat 3D síť** k tvorbě čtyřstěnných
objemových sítí.

Generátor připravuje diskretizaci, na které se řeší fyzikální úloha. Neřeší
žádnou rovnici pole, nepřiřazuje materiály a neprokazuje, že řešení nezávisí na
síti. Tyto části analýzy vysvětlují příslušné příručky úloh, například
[Proudění tekutin](theory_fluid.md) a [Přenos tepla](theory_heat.md).

**Obsah**

1. [Teoretický základ](#1-teoretický-základ)
2. [Grafické uživatelské rozhraní](#2-grafické-uživatelské-rozhraní)
3. [Tutoriál - síť jednotkové krychle](#3-tutoriál---síť-jednotkové-krychle)
4. [Kontrola sítě](#4-kontrola-sítě)
5. [Omezení a řešení problémů](#5-omezení-a-řešení-problémů)
6. [Rozhraní knihovny](#6-rozhraní-knihovny)

---

## 1. Teoretický základ

### 1.1 Oblast, vstupní geometrie a vazby

Nechť `Omega` je trojrozměrná oblast, která se má síťovat. Její hranice je dána
rovinnými trojúhelníky. Další trojúhelníky mohou uvnitř `Omega` oddělovat
materiály nebo podoblasti a předepsané hrany mohou představovat čáry nebo
geometrické prvky, které musí síťování přežít.

Takový popis je **po částech lineární komplex**: geometrie se skládá z bodů,
přímých úseček a rovinných částí. Zakřivený povrch z CAD je reprezentován svými
povrchovými trojúhelníky; generátor nemá k dispozici původní povrch CAD, na
který by mohl nový uzel promítnout.

| Vstup | Význam |
|---|---|
| Uzly | Souřadnice, volitelná značka bodu a volitelná kladná hodnota velikosti sítě |
| Trojúhelníky | Vnější hranice a vnitřní rozhraní se značkami povrchů |
| Hrany | Předepsané úsečky se značkami čar |
| Existující čtyřstěny | Volitelné zdrojové objemy a rozhraní pro rekonstrukci |

Značky jsou celočíselné identifikátory. Umožňují aplikaci přiřadit vygenerované
entity zpět ke skupinám bodů, čar, povrchů a objemů. Samotná knihovna nechápe
značku jako materiál, okrajovou podmínku ani fyzikální jednotku.

Povrch musí být **uzavřený a konformní**. Trojúhelníky se mohou setkávat ve
společném vrcholu nebo podél celé společné hrany. Průsečík, mezera nebo vrchol
ležící uvnitř hrany jiného trojúhelníku bez odpovídajícího rozdělení netvoří
konformní hranici. Také explicitní čárové vazby na povrchu potřebují
odpovídající propojení povrchu. Doporučuje se jednotná orientace povrchu.

Je třeba rozlišovat mezi požadavky knihovny na vstup a postupem v aplikaci.
Volba **Zkontrolovat celistvost povrchu** se v aplikaci může pokusit rozdělit
protínající se prvky ještě před voláním generátoru. Toto předzpracování patří do
`range-model-lib`; samotný `RTetraMesher` je neprovádí.

### 1.2 Čtyřstěny a geometrické míry

Lineární čtyřstěn má polohy čtyř vrcholů `a`, `b`, `c` a `d`. Definujme

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Generátor seřadí výstupní vrcholy tak, aby `D > 0`. Nulový determinant znamená
plochý čtyřstěn; záporný determinant znamená obrácené pořadí vrcholů. Numerická
diagnostika odmítá i nekonečné či nedefinované objemy.

Šest délek hran je `l_ij = |x_j - x_i|`. Dvě míry tvaru, které generátor
používá, se nesmějí zaměňovat:

| Míra | Definice | Pravidelný čtyřstěn |
|---|---|---|
| Poměr poloměr/hrana `q_R` | Poloměr opsané koule `R` dělený nejkratší hranou `l_min` | `sqrt(6)/4`, přibližně `0.6123724` |
| Poměr stran `q_A` | Nejdelší hrana `l_max` dělená nejmenší výškou `h_min` | `sqrt(3/2)`, přibližně `1.224745` |
| Minimální dihedrální úhel | Nejmenší vnitřní úhel mezi dvěma stěnami čtyřstěnu | přibližně `70.52878 degrees` |

**Poměr poloměr/hrana** řídí zjemňování. **Poměr stran** je vypisovaná
statistika. Limit poměru poloměr/hrana `1.6` proto neznamená limit poměru stran
`1.6`.

Je-li `A_i` plocha stěny proti vrcholu `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Střed opsané koule `o = a + r` se najde z

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Pro jednotně orientované normály stěn `n_i` a `n_j` lze vnitřní dihedrální úhel
vyčíslit jako

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

s převodem na stupně. Tento tvar zachovává malé úhly spolehlivěji než odčítání
téměř stejných hodnot při výpočtu arkus kosinu.

**Degenerovaný prvek** (sliver) může mít hrany srovnatelných délek, a přesto
téměř nulový objem. Samotné délky hran nebo poměr poloměr/hrana proto ke
kontrole kvality nestačí: zkontrolujte i dihedrální úhly a počet téměř plochých
prvků.

### 1.3 Počáteční Delaunayova tetraedrizace

`RDelaunayTetrahedralizer` vychází ze vstupních bodů. Vybere nedegenerovaný
počáteční čtyřstěn a zbývající body vkládá přírůstkovou konstrukcí
**Bowyer-Watson**:

1. Najde nový bod v aktuální tetraedrizaci.
2. Najde souvislou dutinu čtyřstěnů, jejichž opsané koule jej obsahují.
3. Tyto čtyřstěny odstraní.
4. Spojí nový bod s trojúhelníkovou hranicí dutiny.
5. Aktualizuje informace o sousedech a poloze vrcholů.

Delaunayova tetraedrizace splňuje podmínku prázdné koule: otevřená opsaná koule
čtyřstěnu neobsahuje žádný jiný vstupní bod. Je to užitečné výchozí uspořádání,
ale nereprodukuje každý předepsaný povrchový trojúhelník ani nezaručuje dobrý
minimální dihedrální úhel.

Body se před vkládáním seřadí podél křivky vyplňující prostor, aby po sobě
jdoucí polohy byly zpravidla blízko sebe. Duplicitní souřadnice zjištěné při
vkládání se přiřadí existujícímu aktivnímu vrcholu. Není to obecné slučování
blízkých uzlů ani oprava povrchu. Přímá výstupní data mohou obsahovat nepoužité
duplicitní vstupní položky, protože pozice vstupních uzlů v seznamu uzlů se
zachovávají.

Vnějšek konvexního obalu představují **fiktivní čtyřstěny** s vrcholem v
nekonečnu. Poskytují explicitní vnějšek pro hledání polohy bodů a pozdější
klasifikaci oblastí; nikdy se neexportují jako konečné prvky.

### 1.4 Robustní predikáty a geometrická tolerance

Topologická rozhodnutí řídí dva predikáty:

| Predikát | Rozhodnutí |
|---|---|
| `orient3d(a,b,c,d)` | Na které straně roviny procházející třemi body leží čtvrtý bod |
| `inSphere(a,b,c,d,p)` | Zda `p` leží uvnitř, vně nebo na opsané kouli kladně orientovaného čtyřstěnu |

`RGeometricPredicates` nejprve vyčíslí výraz v plovoucí řádové čárce spolu s
odhadem chyby. Nejisté znaménko se vyčíslí znovu pomocí rozvojů čísel v plovoucí
řádové čárce. Přesně kosférické konfigurace řeší deterministická symbolická
perturbace založená na pořadí bodů, nikoli fyzický posun uzlů.

Tyto predikáty chrání rozhodnutí o znaménku. Souřadnice, středy opsaných koulí,
vyhlazené polohy a většina hodnot kvality jsou stále veličiny v plovoucí řádové
čárce. Přesné predikáty nečiní přesnou celou sestrojenou geometrii ani
nezaručují, že lze obnovit každý vstup s vazbami.

Bezrozměrná **tolerance koplanarity** má jinou úlohu. Sousední povrchové
trojúhelníky se stejnou značkou mohou patřit do jedné fasety, pokud jejich
normály splňují úhlový test

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

a trojúhelníky leží na opačných stranách své společné hrany. Síť používá také
škálované tolerance orientace, aby v blízkosti roviny nevznikaly numericky
ploché buňky. Tato volba není absolutní vzdálenost pro slučování libovolných
blízkých povrchů ani pro uzavírání otvorů.

### 1.5 Obnova hranice a rovinné fasety

V počáteční Delaunayově síti mohou chybět předepsané hrany nebo trojúhelníky.
Obnova hranice z nich udělá součást čtyřstěnné sítě.

Pracovní hranice obsahuje **podúsečky** a **podstěny**. Podúsečka je hrana,
která se nesmí překlopením odstranit: explicitní čára, okraj skupiny povrchů,
ostrá hrana nebo jiná hrana oddělující fasety. Podstěna je trojúhelník aktuální
triangulace hranice.

Sousední koplanární trojúhelníky se stejnou značkou, které neodděluje podúsečka,
tvoří **fasetu**. Obrys fasety je předepsaný; její vnitřní úhlopříčky se mohou
měnit. Rovinný povrch proto může mít po generování jiné uspořádání trojúhelníků,
i když jeho tvar a skupina povrchu zůstanou zachovány.

Chybějící podúsečky se řeší před chybějícími podstěnami. Obnova může:

- převzít slučitelnou úhlopříčku nebo ověřenou triangulaci rovinné části, která
  již v objemové síti existuje;
- rozdělit úsečku s vazbou;
- vložit uzel na fasetu a nahradit její lokální povrchovou triangulaci;
- zopakovat neúspěšné umístění do středu opsané koule v těžišti trojúhelníku.

Náhrada rovinné části se před potvrzením zkontroluje včetně její hranice, hran s
vazbou, množiny vrcholů, plochy, orientace a značky povrchu. Předejde se tak
vynucování jedné volby rovinných úhlopříček opakovaným dělením.

Vložený bod nahradí objemovou dutinu, jejíž hranice je z tohoto bodu viditelná.
Obnovené hraniční podstěny dutiny blokují, pokud se samy výslovně nenahrazují.
Zjemňování tak nepřekročí již obnovenou stěnu ani rozhraní materiálů.

Obnova má pojistky na délku a množství práce. Současné minimální měřítko dělení
vychází z úhlopříčky ohraničujícího kvádru modelu `L_model`:

```
l_split = 1e-8 * L_model
```

Prvek s vazbou může této meze dosáhnout opakovaným dělením při obnově i tehdy,
když má původní povrch mnohem větší trojúhelníky. Selhání v tomto měřítku je
selháním obnovy, nikoli důkazem, že se vstupní trojúhelníky protínají.

### 1.6 Odstranění vnějšku a klasifikace oblastí

Po obnově působí trojúhelníky v grafu sousednosti čtyřstěnů jako překážky.
Klasifikace se nejprve šíří z fiktivních čtyřstěnů bez překročení těchto
překážek. Všechny konečné buňky, kterých takto dosáhne, jsou mimo oblast a z
exportované sítě se vyloučí.

Každá zbývající souvislá množina čtyřstěnů se stane **oblastí**. To umožňuje
samostatná tělesa a konformní vnitřní rozhraní materiálů.

Uzavřený vnitřní plášť není automaticky prázdná dutina. Odděluje další
ohraničenou oblast, která se také síťuje. Průchozí otvor spojený s vnějškem je
jiný případ: jeho prázdný prostor je dosažitelný šířením z vnějšku.
`RTetraMeshData` nemá explicitní vstup pro označení otvorů, kterým by bylo možné
odstranit libovolnou uzavřenou oblast. Při modelování vnořených plášťů
zkontrolujte, které oblasti zůstaly.

### 1.7 Zjemňování: velikost, tvar a narušení

Se zapnutou volbou **Kvalitní síť** zařadí `RTetraMeshRefiner` nevyhovující
buňky do prioritní fronty. Porušení velikosti se řeší před porušeními tvaru.

Čtyřstěn lze označit ke zjemnění, pokud nevyhoví kterémukoli aktivnímu kritériu:

```
V > V_max                          kritérium maximálního objemu
R / l_min > q_max                  kritérium poloměr/hrana
theta_min,free < theta_requested    kritérium dihedrálního úhlu
R > 0.75 * h                       kritérium funkce velikosti sítě
```

`h` je průměr kladných hodnot velikosti sítě ve vrcholových uzlech buňky.
Velikosti pro nové uzly se interpolují z existujících informací o síti. Je-li
aktivní maximální objem i funkce velikosti, mohou buňku jako příliš velkou
označit obě.

Funkce velikosti je požadované lokální měřítko, nikoli příslib, že každá hrana
bude ležet mezi minimální a maximální délkou hrany zadanou v rozhraní. Samotný
test buňky používá poloměr opsané koule. Pro srovnání, pravidelný čtyřstěn s
délkou hrany `a` má

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Zjemňování navrhne střed opsané koule. Pokud by jeho dosažení nebo vložení
narušilo hranu nebo stěnu s vazbou, zváží se místo toho rozdělení tohoto
hraničního prvku. Vkládání podléhá také kontrolám minimálního rozestupu a
ochrany geometrických prvků. Po přijatém vložení následuje lokální oprava a nově
vzniklé špatné buňky se vrátí do fronty.

Dvojice předepsaných stěn určuje dihedrální úhel mezi nimi. Při kontrole
požadovaného minimálního dihedrálního úhlu generátor odděluje takové
**geometricky vázané** úhly od volných úhlů. Dělením nelze odstranit úhel
vynucený vstupním povrchem, aniž by se tento povrch změnil.

Zjemňování omezuje počet průchodů, limity opakování, minimální délky, pojistky
rozestupu a limity počtu uzlů. Může vrátit platnou síť, která stále nesplňuje
cíle kvality nebo velikosti. O tom, zda se cílů dosáhlo, vypovídají upozornění a
konečné počty, nikoli samotné úspěšné dokončení.

### 1.8 Omezená lokální optimalizace

`RTetraMeshOptimizer` provede po klasifikaci počáteční opravu. Při zapnutém
kvalitním síťování provede po zjemnění také závěrečnou optimalizaci. Opravy jsou
lokální operace včetně překlápění stěn a hran, přemístění vhodných přidaných
vnitřních vrcholů a omezených pokusů o výměnu části sítě nebo umístění bodu u
problematických buněk.

Optimalizátor kontroluje u navržených náhrad kladný objem, propojení,
konzistenci oblastí, předepsané stěny a hrany a přijatelnost kvality. Hraniční
vrcholy se vyhlazováním neposouvají mimo svůj povrch. Původní vstupní vrcholy se
operacemi přemístění přidaných vnitřních vrcholů nepřemisťují.

Hodnocení kvality zahrnuje střední poměr

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 přes šest hran )
```

který má pro pravidelný čtyřstěn hodnotu `1` a blíží se k `0`, když se buňka
zplošťuje. Posuzuje se spolu s mírami poloměr/hrana a dihedrálních úhlů podle
pravidel přijetí pro jednotlivé fáze.

Generátor neslibuje globální optimum ani ukončení až při dokonalé kvalitě.
Uspořádané průchody, návštěvy částí sítě a pokusy o umístění mají konečné
limity. Zpráva o dosaženém limitu fronty popisuje limit práce; neznamená
neplatný prvek ani selhání obnovy hranice.

### 1.9 Lineární a kvadratický výstup

Geometrická síť se generuje ze čtyřuzlových čtyřstěnů. Při výstupu **Kvadratické
(druhý řád)** se poté do středu každé jedinečné hrany přidá jeden uzel, který
sdílejí všechny prvky u této hrany:

| Entita | Lineární | Kvadratická |
|---|---|---|
| Hrana | 2 vrcholové uzly | 2 vrcholové uzly a 1 uzel ve středu hrany |
| Trojúhelník | 3 vrcholové uzly | 3 vrcholové uzly a 3 uzly ve středu hran |
| Čtyřstěn | 4 vrcholové uzly | 4 vrcholové uzly a 6 uzlů ve středu hran |

Pro barycentrické souřadnice čtyřstěnu `L_0` až `L_3` jsou standardní
kvadratické tvarové funkce těchto uzlů

```
N_i  = L_i * (2 * L_i - 1)     vrchol i
N_ij = 4 * L_i * L_j           hrana i-j
```

Středové uzly zůstávají na přímých hranách. Volba druhého řádu nepromítne
fasetovou hranici na zakřivený povrch CAD, nezlepší tvar lineárních buněk ani
neprovede další zjemnění. Statistika kvality používá geometrii vrcholových uzlů;
přidané středové uzly se počítají zvlášť.

Kvadratický výstup také neznamená, že tyto typy prvků podporuje každý fyzikální
řešič. Před volbou řádu pro analýzu si prostudujte příslušnou příručku úlohy.

### 1.10 Rekonstrukce a přenos výsledků

Volba **Znovu vytvořit síť (zachovat stávající uzly)** poskytne existující
čtyřstěny jako dodatečnou informaci o oblastech a jejich rozhraních. Stěny
oddělující různé značky zdrojových objemů se obnoví, i když tam model nemá
explicitní povrchové trojúhelníky.

Rekonstrukce přesto začíná novou tetraedrizací vstupních vrcholových uzlů.
Nezachová každý starý prvek, každou starou stěnu ani stará čísla prvků. Výstupní
oblasti se ke značkám zdrojových objemů přiřazují vzorkováním zdrojových
čtyřstěnů. Po složitém přesíťování zkontrolujte přiřazení oblastí a materiálů.

Na úrovni aplikace se vstup druhého řádu před generováním zredukuje na geometrii
vrcholových uzlů. Je-li požadován výstup druhého řádu, vytvoří se nové středové
uzly. Při přímém volání knihovny si odpovídající převod vstupu musí zajistit
volající.

Volbu **Ponechat vypočtené výsledky** zajišťuje `RMeshResultsInterpolator` v
`range-model-lib`. Uzlové proměnné se přenášejí interpolací na prvku; prvkové
proměnné přebírají hodnoty z nalezených zdrojových prvků odpovídajícího druhu.
Leží-li nová poloha mimo starou síť, lze použít informaci o nejbližším prvku.

Tento přenos není nové řešení ani konzervativní projekce hmotnosti, energie nebo
sil. Před přijetím výsledků na nové síti zkontrolujte bilance a úlohu znovu
vyřešte.

---

## 2. Grafické uživatelské rozhraní

Příkazem `Geometrie` -> `Objem` -> `Generovat čtyřstěnnou síť` otevřete dialog
**Generovat 3D síť**. Stručnější popis akce je v dokumentu [Generovat
čtyřstěnnou
síť](../../actions/cs/action_geometry-volume_generate_tetrahedra.md).

Ke generování geometrie není potřeba materiál ani typ úlohy. Potřebné jsou až
později pro analýzu, která ji používá.

### 2.1 Řád a kontroly geometrie

| Ovládací prvek | Význam pro generátor Range |
|---|---|
| Řád prvků | Lineární nebo kvadratický výstup; předvolí se řád existující objemové sítě |
| Zkontrolovat celistvost povrchu | Pokus o rozdělení průsečíků před generováním; u modelu bez objemů je ve výchozím stavu zapnuto |
| Znovu vytvořit síť (zachovat stávající uzly) | Použije existující čtyřstěnné oblasti a rozhraní; dostupné, pokud již objemy existují |
| Ponechat vypočtené výsledky | Interpoluje existující proměnné na novou síť; dostupné, pokud proměnné existují |

Aplikace síťuje pracovní kopii. Vygenerovaný model se vrátí do relace po
úspěšném generování a konsolidaci. Verzi modelu před generováním uloží úloha
síťování v aplikaci.

Zpracování celistvosti povrchu nenahrazuje kontrolu geometrie. I povrch bez
průsečíků může mít mezeru, visící uzel, neslučitelná rozhraní nebo prvky, které
obnova nedokáže vyřešit.

### 2.2 Nastavení kvality

| Ovládací prvek | Význam |
|---|---|
| Kvalitní síť | Zapne zjemňování podle velikosti a kvality a závěrečnou optimalizaci; obnova hranice a počáteční oprava proběhnou i při vypnuté volbě |
| Maximální objem prvku | Kladná požadovaná horní mez objemu; `0` toto kritérium vypne |
| Generovat funkci velikosti sítě | Vytvoří prostorově proměnné požadované měřítko z existující proměnné výsledků |
| Zdrojová proměnná | Výsledek, jehož prostorový gradient řídí pole velikosti, včetně změn směru vektorových výsledků |
| Minimální délka hrany | Dolní požadovaná hodnota pole velikosti, přiřazená místům s velkou změnou |
| Maximální délka hrany | Horní požadovaná hodnota pole velikosti, přiřazená místům s malou změnou |

Nastavení pole velikosti vyžadují existující proměnnou a používají se, jen
jsou-li zapnuty obě volby **Kvalitní síť** a **Generovat funkci velikosti
sítě**. Funkce velikosti se nevytvoří pouhým opětovným otevřením dialogu: je to
výslovná volba. Zvolte kladné délky, přičemž minimum nesmí být větší než
maximum. Pole velikosti sleduje **změnu na jednotku vzdálenosti**, nikoli
hodnotu ani velikost vybraného výsledku. Pro každý prvek je ukazatelem největší
směrová změna mezi dvojicí uzlů

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

kde je v čitateli u vektorových výsledků eukleidovská norma rozdílů složek.
Rychlostní pole, které mění směr, proto může vyžádat zjemnění i při konstantní
velikosti rychlosti. Prvkové výsledky se nejprve interpolují do uzlů. Každý uzel
dostane největší ukazatel ze svých přilehlých prvků.

Nulové gradienty a gradienty nepřevyšující `0.001`násobek nejsilnějšího
gradientu použijí hodnotu **Maximální délka hrany**. Rozdíly na úrovni
zaokrouhlovací chyby se ignorují. Silnější gradienty snižují požadovanou
velikost směrem k hodnotě **Minimální délka hrany**; dialog dosáhne nasycení při
polovině nejsilnějšího gradientu. Porovnání je relativní v rámci vybraného pole,
nikoli absolutní práh v jednotkách teploty, tlaku nebo jiné proměnné. Rovnoměrný
nenulový gradient vyžaduje rovnoměrnou velikost. Konstantní pole vyžaduje všude
největší velikost.

Pole velikosti neodstraňuje existující uzly ani nevypíná ostatní kritéria
zjemňování. Aby malý globální limit objemu nevynucoval zjemnění v plochých
oblastech, nastavte **Maximální objem prvku** na `0` nebo zvolte přiměřeně hrubý
limit a **Maximální délka hrany** nastavte na požadované hrubé měřítko. Lokální
zjemnění si stále mohou vyžádat požadavky na kvalitu prvků a obnova hranice.

Současné výchozí hodnoty aplikace zahrnují limit poloměr/hrana `1.6`, maximální
objem `0.1 m^3`, lineární prvky a zapnuté kvalitní síťování. Aplikace předává
generátoru Range cílový minimální dihedrální úhel **10 stupňů**. Poměr
poloměr/hrana, cíl dihedrálního úhlu, tolerance a limit počtu uzlů knihovny
nemají v tomto dialogu samostatné ovládací prvky. Část 6 rozlišuje výchozí
hodnoty knihovny a nastavení aplikace.

### 2.3 Jednotky a měřítko modelu

Aplikace označuje objem v `m^3` a délky pole velikosti v `m`. Před nastavením
kterékoli z hodnot se ujistěte, že importované souřadnice používají zamýšlené
měřítko. Model importovaný tisíckrát větší má objemy miliardkrát větší.

Samotná knihovna nepřiřazuje žádnou soustavu jednotek. Používají-li její
souřadnice jednotku délky `U`, velikosti sítě používají `U` a limity objemu
`U^3`. Úhly jsou ve stupních a poměry tvaru jsou bezrozměrné.

Při přibližně rovnoměrném trojrozměrném zjemnění může poloviční měřítko délky
vyžadovat zhruba osmkrát více buněk. Detaily hranice, opravy kvality a vazby
mohou tento odhad výrazně změnit.

---

## 3. Tutoriál - síť jednotkové krychle

Tento příklad odděluje kontrolu sítě od jakéhokoli fyzikálního řešení. Použijte
čistě povrchovou krychli od `(0,0,0)` po `(1,1,1)` v metrech se šesti uzavřenými
stěnami. Triangulovaná verze má osm vrcholů a dvanáct trojúhelníků. Část 6.2
obsahuje úplný příklad použití knihovny přesně pro tuto geometrii.

Analytické kontroly jsou

```
Objem oblasti = 1 m^3
Vnější plocha = 6 m^2
```

### Krok 1 - zkontrolujte povrch

Vytvořte nebo importujte uzavřenou krychli, ověřte její rozměry a zkontrolujte
otevřené hrany, duplicitní stěny a nekonzistentní propojení. Povrch, který v
zobrazení pouze vypadá uzavřený, může stále obsahovat různé uzly na zdánlivě
stejném místě.

Před změnou sítě model uložte. Skupiny povrchů zachovejte, pokud mají jednotlivé
stěny později dostat různé okrajové podmínky.

### Krok 2 - zvolte generátor a mírnou velikost

Otevřete **Generovat 3D síť** a nastavte:

| Nastavení | Hodnota |
|---|---|
| Generátor sítě | Range |
| Řád prvků | Lineární (první řád) |
| Zkontrolovat celistvost povrchu | Zapnuto |
| Znovu vytvořit síť (zachovat stávající uzly) | Vypnuto pro tento čistě povrchový model |
| Ponechat vypočtené výsledky | Vypnuto; příklad nemá proměnné řešení |
| Kvalitní síť | Zapnuto |
| Maximální objem prvku | `0.01 m^3` |
| Generovat funkci velikosti sítě | Vypnuto |

Klikněte na **OK**. Generátor obnoví povrch, klasifikuje uzavřenou oblast,
zjemní buňky a optimalizuje síť.

### Krok 3 - před řešením si přečtěte výsledek

Ověřte, že vznikl jeden objem a že nebyly hlášeny neplatné prvky. Součet objemů
čtyřstěnů má být `1 m^3` a vnější plocha má zůstat `6 m^2` s numerickou
přesností.

Pokud každý prvek splňuje `V <= 0.01 m^3`, je k vyplnění této krychle třeba
alespoň 100 čtyřstěnů. Je to dolní mez, nikoli předpověď přesného počtu buněk:
kritéria tvaru mohou vyžadovat více buněk a upozornění může signalizovat
nesplněný cíl velikosti.

Zkontrolujte rozsahy kvality, histogramy a čítače upozornění. Zpráva o úspěšném
dokončení generování kontrolu těchto hodnot nenahrazuje.

### Krok 4 - zjemněte a porovnejte

Zopakujte postup s `Maximální objem prvku = 0.00125 m^3` a uchovejte si kopii
první sítě. Cílový objem se tím dělí osmi a měřítko délky pravidelného čtyřstěnu
se zmenší přibližně na polovinu.

Obě sítě mají představovat tutéž krychli a zachovat její skupiny povrchů. Jejich
počty uzlů, počty prvků ani vnitřní úhlopříčky nemusí být v pevném poměru. Je-li
přiřazena fyzikální úloha, porovnejte na obou sítích i vhodný výsledek; samotná
geometrická platnost nedokazuje konvergenci řešení.

### Krok 5 - porovnejte kvadratický výstup

Vygenerujte první síť znovu s volbou **Kvadratické (druhý řád)**. Při jinak
stejných nastaveních generování závěrečný převod přidá k lineární topologii
sdílené středové uzly. Míry kvality vrcholových uzlů nezlepší. Zkontrolujte
samostatný počet středových uzlů a před spuštěním ověřte, že zvolený fyzikální
řešič přijímá kvadratické prvky.

---

## 4. Kontrola sítě

### 4.1 Geometrie, topologie a skupiny

Než se na vygenerovanou síť spolehnete, zkontrolujte:

- Existují očekávané oblasti; žádná uzavřená oblast nebyla omylem považována za
  dutinu.
- Vnitřní rozhraní oddělují zamýšlené skupiny objemů.
- Plocha vnějšího povrchu a celkový uzavřený objem odpovídají zamýšlenému
  modelu.
- Značky povrchů, čar a bodů stále odpovídají zamýšleným skupinám a podmínkám
  aplikace.
- Počet neplatných prvků je nula a každý exportovaný čtyřstěn má kladný
  orientovaný objem.

V uzavřené síti patří vnější trojúhelníková stěna jednomu čtyřstěnu. Běžná
vnitřní stěna patří dvěma čtyřstěnům. Při `T` čtyřstěnech a `F_ext` vnějších
stěnách splňuje počet jedinečných trojúhelníkových stěn vztah

```
F = (4 * T + F_ext) / 2
```

pro konformní varietní (manifold) čtyřstěnnou síť. Také trojúhelníky vnitřních
rozhraní materiálů sdílejí dva čtyřstěny; nejsou to vnější stěny.

### 4.2 Statistika a vzorky histogramů

Podrobný výpis generování obsahuje zarovnané tabulky ve stylu Range se vstupními
a výstupními počty, minimy a maximy kvality a histogramy.

| Tabulka nebo pole | Výklad |
|---|---|
| Vstupní uzly a povrchové trojúhelníky | Data předaná generátoru, před přidáním uzlů |
| Vstupní hrany s vazbou | Explicitní úsečky a úsečky odvozené z geometrie po inicializaci hranice; nejen původně nakreslené čárové prvky |
| Označení otvorů | Nula, protože vstupní typ nemá explicitní seznam označení otvorů |
| Vygenerované uzly | Vrcholové uzly a u kvadratického výstupu i další středové uzly |
| Stěny vnější hranice | Stěny sousedící pouze s jedním exportovaným čtyřstěnem |
| Stěny na vstupních fasetách | Obnovené trojúhelníky hranice a rozhraní |
| Přidané uzly na fasetách/úsečkách/uvnitř | Kde byly vloženy Steinerovy uzly |
| Středové uzly | Uzly přidané závěrečným kvadratickým převodem, odděleně od zjemňování |
| Minimální vstupní úhly | Úhly v původních vstupních trojúhelnících a mezi sousedními vstupními fasetami, nikoli úhly výstupních buněk |

Histogram poměru stran má **jeden vzorek na platný čtyřstěn**. Histogramy úhlů
stěn mají **dvanáct vzorků na platný čtyřstěn**, po třech pro každou z jeho čtyř
stěn. Histogramy dihedrálních úhlů mají **šest vzorků na platný čtyřstěn**.
Vnitřní stěna přispívá přes obě přilehlé buňky; histogram úhlů stěn není
histogramem jedinečných hraničních trojúhelníků.

Třídy histogramů jsou:

- Poměr stran: prahy `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, potom
  neomezená horní třída. Přesná hodnota prahu patří do nižší třídy.
- Úhly stěn: třídy po deseti stupních od `0` do `180 degrees`.
- Dihedrální úhly: `0-5`, `5-10`, třídy po deseti stupních po `70-80`, `80-110`,
  třídy po deseti stupních po `160-170`, potom `170-175` a `175-180 degrees`.

Neplatné buňky se počítají zvlášť a do výpočtu rozsahů a histogramů nevstupují.
Nízký počet v histogramu nesmí zakrýt nenulový počet neplatných prvků.

### 4.3 Upozornění na kvalitu

Závěrečný souhrn vazeb říká více než jediný minimální úhel:

| Čítač | Význam |
|---|---|
| Poloměr/hrana | Buňky překračující aktivní cíl poloměr/hrana |
| Dihedrální úhel | Buňky s úhlem pod cílem, který není mezi dvěma předepsanými stěnami |
| Objem/velikost | Buňky nesplňující aktivní kritérium objemu nebo poloměru opsané koule a funkce velikosti |
| Téměř ploché | Buňky s `6*V/l_max^3 < 1e-12` |
| Neplatné | Buňky s neplatným propojením, nekladným nebo nekonečným objemem |
| Geometricky vázané úhly | Buňky s úhlem pod cílem mezi předepsanými stěnami |

Hodnota `p95` poměru poloměr/hrana je empirický 95. percentil hodnot
poloměr/hrana buněk. Není to percentil poměru stran. Zkontrolujte rozdělení i
jeho nejhorší buňky; dobrý percentil může existovat vedle několika velmi
špatných prvků.

Výpis úhlů pod jeden stupeň rozlišuje dvojice vnitřních/volných stěn a dvojice
předepsaných stěn. Buňka se může objevit v obou kategoriích, proto se tyto počty
nesmějí jednoduše sčítat jako disjunktní množiny.

**Upozornění aplikace na degenerované prvky** je další, samostatná kontrola
založená na poměrech vzdáleností uzlů. Může označit povrchové i objemové prvky.
Není totožná s testem minimálního dihedrálního úhlu ani s testem téměř plochých
prvků v generátoru.

### 4.4 Průběh, profilování a diagnostický export

Popisky průběhu rozlišují přípravu, obnovu hranice, zjemňování, opravu,
optimalizaci, kvadratický převod a diagnostiku. Procenta popisují aktuálně
měřený seznam práce, nikoli podíl celkového času ani odhad zbývajícího času.
Adaptivní práce může narůst, když dělení vytvoří další buňky.

Záznam obsahuje i časy jednotlivých fází a čítače práce, například vyhodnocení
kvality, zásahy mezipaměti, prohledávání okolí vrcholů, návštěvy částí sítě a
dosažené limity. Pomáhají zjistit, zda dlouhý běh tráví čas obnovou geometrie,
přidáváním uzlů nebo pokusy o lokální opravu kvality.

Při přímém volání knihovny lze nastavením `qualityReportPath` vyžádat
diagnostickou zprávu ve formátu JSON. Obsahuje souhrn kvality a až 50 nejhorších
buněk, jejich sousedy, vazby a informace o pokusech o opravu. Tato volba nemá v
dialogu **Generovat 3D síť** samostatný ovládací prvek.

### 4.5 Konvergence fyzikálního výsledku podle sítě

Geometricky platná síť je nezbytná, ale nezaručuje přesné řešení metodou
konečných prvků. Zopakujte analýzu na jemnější síti a porovnejte veličinu, na
které záleží: posunutí, tepelný tok, tlakovou ztrátu, reakční sílu nebo jinou
významnou veličinu.

Funkce velikosti řízená výsledkem používá rozdíly existující proměnné k vyžádání
většího detailu. Není to ověřený odhad chyby. Přeinterpolování starých výsledků
na jemnější síť bez nového řešení není studií konvergence.

---

## 5. Omezení a řešení problémů

### 5.1 Geometrická a numerická omezení

- **Pouze po částech rovinná geometrie.** Zjemňování povrchu sleduje dodanou
  triangulaci. Zakřivení CAD se ze souboru STL ani vkládáním středových uzlů
  neobnoví.
- **Vyžaduje se konformní vstup.** Knihovna neprovádí libovolné opravy CAD,
  booleovská sjednocení, uzavírání mezer ani opravu průsečíků. Předzpracování v
  aplikaci je samostatný, omezený pokus o zlepšení vstupu.
- **Bez explicitních označení otvorů.** Síťuje se každá ohraničená oblast, která
  zůstane po klasifikaci vnějšku. Vnořené pláště samy o sobě nevyžadují prázdnou
  uzavřenou dutinu.
- **Bez obecné záruky kvality.** Ostré úhly, úzké prvky a chráněné vazby mohou
  zabránit dosažení požadovaných cílů poloměr/hrana, úhlu nebo velikosti.
- **Omezená práce.** Limity uzlů, průchodů, rozestupu a částí sítě brání
  nekonečné opravě; mohou ponechat porušení kvality nebo ukončit obnovu hranice
  chybou.
- **Čtyřstěnné objemové sítě.** Generátor nevytváří hexaedrické mřížky,
  prizmatické mezní vrstvy, vážené Delaunayovy sítě ani sítě se směrově
  anizotropním polem velikosti.
- **Rekonstrukce mění propojení.** Zachovává geometrii vstupních vrcholových
  uzlů a používá staré oblasti, ale neslibuje zachování starých čísel prvků ani
  každé staré úhlopříčky.
- **Přenos výsledků vyžaduje ověření.** Interpolace není konzervativní
  přemapování ani řešení rovnováhy.

### 5.2 Výklad běžných výsledků

| Výsledek | Kontrola nebo další krok |
|---|---|
| Trojúhelníky neuzavírají žádný objem | Zkontrolujte mezery, nepropojené spoje a chybějící stěny; vizuálně uzavřený plášť může být topologicky otevřený |
| Hraniční hranu nebo trojúhelník nelze rozdělit | Přečtěte si uvedený důvod odmítnutí, identifikátory uzlů, přesné souřadnice a minimální měřítko dělení; před změnou tolerancí prozkoumejte dané místo |
| Nenašly se průsečíky trojúhelníků, ale obnova selhala | Zkontrolujte konformnost, velikost detailů a numerické limity obnovy; kontrola průsečíků není úplným testem síťovatelnosti |
| Pojistky zjemňování odmítly vložení | Zkontrolujte úzké prvky a vázané úhly; vynucení dalších vložení není automaticky správným řešením |
| Dosažen limit fronty nebo uzlů | Zjistěte, které cíle zůstaly nesplněny a zda je opodstatněná další práce nebo změna geometrie |
| Neočekávaná oblast navíc uvnitř pláště | Ověřte rozdíl mezi uzavřenou oblastí materiálu a požadovanou dutinou |
| Více uzlů po změně pouze řádu prvků | Zkontrolujte počet středových uzlů; kvadratický převod přidá interpolační uzly bez dalšího lineárního zjemnění |
| Výsledky na nové síti se po opětovném řešení změnily | Porovnejte zvlášť chybu interpolace, chybu diskretizace a konvergenci fyzikálního řešení |

Toleranci koplanarity nezvětšujte naslepo jen proto, aby selhávající případ
prošel. Mění geometrickou klasifikaci a může smazat rozdíly, které model
potřebuje. Podobně samotné zmenšení minimálního měřítka dělení může prodloužit
opakované dělení, aniž by se chybějící vazba obnovila.

---

## 6. Rozhraní knihovny

### 6.1 Třídy, výchozí hodnoty a rozsah voleb

`range-element-lib` závisí na `range-base-lib` a Qt a pracuje s jednoduchými
daty sítě. Nezávisí na `RModel` ani na relaci aplikace. Převod z modelu aplikace
a zpět patří třídě `RModelTetraMesh` v `range-model-lib`.

| Třída | Odpovědnost |
|---|---|
| `RTetraMesher` | Celý postup generování |
| `RTetraMeshData` | Uzly, hrany, trojúhelníky, čtyřstěny, značky a sousedé |
| `RTetraMeshOptions` | Nastavení generování, zjemňování a výpisů |
| `RGeometricPredicates` | Robustní znaménka orientace a polohy vůči kouli |
| `RDelaunayTetrahedralizer` | Počáteční tetraedrizace bodů |
| `RTetraMesh` | Hledání polohy bodů, dutiny, propojení a lokální náhrady |
| `RBoundaryRecovery` | Předepsané úsečky/fasety a klasifikace oblastí |
| `RTetraMeshRefiner` | Zjemňování podle velikosti/tvaru a pojistky vkládání |
| `RTetraMeshOptimizer` | Omezená oprava a zlepšování kvality |
| `RTetraMeshQuality` | Hodnocení kvality a diagnostika vazeb |
| `RTetraMeshStatistics` | Počty, rozsahy a histogramy pro podrobný výpis |

Toto jsou **přímé výchozí hodnoty knihovny**, nikoli kopie všech nastavení
aplikace:

| Metoda `RTetraMeshOptions` | Výchozí hodnota | Význam |
|---|---|---|
| `setVerbose(bool)` | `false` | Podrobná statistika a výpis profilování |
| `setReconstruct(bool)` | `false` | Použít zdrojové čtyřstěny pro oblasti/rozhraní |
| `setQualityMesh(bool)` | `true` | Zjemňování a závěrečná optimalizace |
| `setRadiusEdgeRatio(double)` | `2.0` | Maximální požadovaný `R/l_min`; nekladná hodnota tento test zjemňování vypne |
| `setMinDihedralAngle(double)` | `0 degrees` | Explicitní cíl minimálního úhlu při zjemňování; zapínají jej kladné hodnoty |
| `setVolumeConstraint(double)` | `0` | Cíl maximálního objemu; zapínají jej kladné hodnoty |
| `setUseSizeFunction(bool)` | `false` | Použít kladné velikosti zadané ve vstupních uzlech |
| `setTolerance(double)` | `1e-8` | Relativní tolerance koplanarity |
| `setMaxSteinerNodes(unsigned int)` | `0` | Použít interní výchozí limit, v současnosti 5 000 000 přidaných uzlů |
| `setElementOrder(int)` | `1` | Lineární výstup; `2` vyžádá převod se středovými uzly |
| `setQualityReportPath(string)` | prázdná | Volitelný diagnostický soubor JSON |

Limity uzlů řídí množství práce, nikoli přesný konečný počet uzlů. Rozdělení
hranice může vyžadovat více než jedno vložení, než se limit zjemňování znovu
zkontroluje; také obnova a optimalizace mají vlastní pravidla omezení práce.
Kvadratické středové uzly se přidávají až poté a nepatří do Steinerova limitu
zjemňování. Počáteční obnova hranice má vlastní pojistku, v současnosti menší z
hodnot limitu uzlů a `100*N_input + 100000` přidaných uzlů.

### 6.2 Příklad - vygenerujte a zkontrolujte jednotkovou krychli

Následující příklad v jazyce C++ používá stejná nastavení jako první síť
tutoriálu. Hlavičkové soubory a závislosti linkování poskytuje cíl CMake
`range-element-lib`. Větší aplikace by měla ošetřit i `RError` při selhání
generování.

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

Exportované čtyřstěny nesou značky oblastí a indexy sousedů. Chybějící soused je
`RTetraMeshData::noTetrahedron`. Kontrolujte vygenerované značky oblastí a
nespoléhejte se na konkrétní pořadí buněk ani na přesný počet čtyřstěnů.

U kvadratických dat zůstává propojení vrcholů v `nodeIDs`; další indexy jsou v
`midNodeIDs`, případně v `midNodeID` u hrany. Pořadí hran čtyřstěnu je
`0-1, 1-2, 2-0, 0-3, 1-3, 2-3`; pořadí hran trojúhelníku je `0-1, 1-2, 2-0`.
Středové uzly následují ve výstupním seznamu uzlů za vstupními a Steinerovými
uzly.

Při přímém volání s rekonstrukcí kvadratických dat je třeba nejprve dodat
odpovídající lineární popis s vrcholovými uzly. Obal v aplikaci tento převod
provádí; předání každého středového uzlu jako nového samostatného vrcholu je
jiný vstup síťování.
