# Elektrostatika a magnetostatika

Tento tutoriál ukazuje celý postup analýzy typu **Electro-statics** (elektrostatika) a **Magneto-statics** (magnetostatika), od prázdneho modelu až po správu: medená tyč sa pripojí na malé napätie, vypočíta sa prúd, ktorý ňou preteká, a vyhodnotí sa magnetické pole tohto prúdu.

Tieto dva typy úloh vždy pracujú ako dvojica. **Electro-statics** počíta elektrický potenciál, elektrické pole, prúdovú hustotu a Joulovo teplo. **Magneto-statics** prevezme prúdovú hustotu a pomocou Biotovho-Savartovho zákona vyhodnotí magnetické pole, ktoré vytvára. Na poradí záleží, preto sa úloha elektrostatiky rieši vždy ako prvá.

Postup:

1. Vytvoriť geometriu
2. Nastaviť úlohu
3. Vyriešiť úlohu
4. Spracovať výsledky
5. Vytvoriť správu

Tyč je dlhá `0,1` `[m]` a má štvorcový prierez `0,01` `[m]` krát `0,01` `[m]`. S týmito rozmermi sa ručné výpočty na konci nastavenia dajú ľahko sledovať.

_Poznámka: Číselné polia používajú oddeľovač desatinných miest vášho systému, napr. `0,01` namiesto `0.01` v systéme s desatinnou čiarkou. Snímky obrazovky v tomto tutoriáli boli vytvorené v takomto systéme._

## 1. Vytvoriť geometriu

### 1.1 Vytvoriť nový model

**Menu:** _Súbor -> Nový model_

Ako názov modelu zadajte **Bar** (popis je nepovinný) a kliknite na **OK**.

![Nový model](image-EM-New_model.png)

Keďže novo vytvorený model nemá priradenú žiadnu úlohu, zobrazí sa dialóg **Vybrať úlohu**. Kliknite na **Zatiaľ preskočiť**; úloha sa vyberie v [kroku 2](#2-nastaviť-úlohu), keď bude geometria hotová.

### 1.2 Nakresliť tyč

**Menu:** _Geometria -> Kresliť -> Nakresliť kváder_

Na pravej strane hlavného okna sa zobrazí panel **Kresliť objekt**. Hodnoty nastavte tak, aby tyč ležala pozdĺž osi X:

| Vlastnosť | Hodnota |
|---|---|
| Poloha | 0;0;0 |
| X veľkosť | 0,1 |
| Y veľkosť | 0,01 |
| Z veľkosť | 0,01 |
| X delení | 10 |
| Y delení | 1 |
| Z delení | 1 |

Hodnotu zmeníte tak, že na ňu dvakrát kliknete, napíšete novú a stlačíte _Enter_. Ponechajte zaškrtnuté **Zlúčiť blízke uzly**, kliknite na **OK** a potom otázku **Kresliť objekty?** potvrďte tlačidlom **Áno**.

![Nakresliť kváder](image-EM-Draw_hexahedron.png)

Tyč sa do modelu pridá ako jeden **povrchový** celok tvorený štvoruholníkovými prvkami. Rozmery tyče sa zobrazia v 3D oblasti.

### 1.3 Označiť steny

Okrajové podmienky možno priradiť iba celkom a v tejto chvíli patria všetky steny tyče tomu istému **povrchovému** celku. Rozdeľte ho na logické povrchy **označením**:

**Menu:** _Geometria -> Povrch -> Označiť povrch_

Nič nie je vybraté, preto je predvolená možnosť **Automaticky označiť všetky celky**. Ponechajte **Oddelovací uhol** `45` a kliknite na **Ok**. Steny sa zoskupia podľa uhla, čím vznikne jeden celok pre každú zo šiestich stien tyče.

![Označiť povrch](image-EM-Mark_surface_dialog.png)

V **strome modelu** rozbaľte skupinu **Povrchy**. Štyri dlhé steny (**Surface 1** až **Surface 4**) sa skladajú z desiatich prvkov, dve koncové steny (**Surface 5** a **Surface 6**) z jediného prvku. Práve koncové steny ponesú elektrický potenciál, preto ich premenujte dvojklikom na ich názvy v **strome modelu**:

- **Surface 6**, stena v `x = 0`, na **Ground**
- **Surface 5**, stena v `x = 0.1`, na **Supply**

_Poznámka: Ak si nie ste istí, o ktorú stenu ide, vyberte celok v **strome modelu** a zvýrazní sa v 3D oblasti. Na tom, ktorá z nich je ktorá, výsledok nezávisí, závisí od toho iba znamienko smeru prúdu._

### 1.4 Vygenerovať objemovú sieť

Oba typy úloh sa riešia na objemovej sieti.

**Menu:** _Geometria -> Objem -> Generovať tetrahedrónovú sieť_

Predvyplnené hodnoty v dialógu **Generovať 3D sieť** (generátor siete **Range**, **lineárne** prvky a **Maximálny objem prvku** `1e-08` `[m^3]`) postačia. Kliknite na **OK**.

![Generovať 3D sieť](image-EM-Generate_mesh_dialog.png)

Po dokončení generovania siete sa v **strome modelu** objaví nová skupina **Objemy** s celkom **Volume 1**. S predvyplnenými hodnotami sa objem skladá z 1693 tetraédrov a 517 uzlov. Hlásenie o takmer plochých prvkoch v záložke **Výstup aplikácie** je upozornenie generátora siete na kvalitu a pri tejto jednoduchej tyči ho možno ignorovať.

### 1.5 Uložiť model

**Menu:** _Súbor -> Uložiť model_

Dialóg **Uložiť model** ponúkne názov súboru **Bar.json** a priečinok **data**. Potvrďte kliknutím na **Uložiť**.

## 2. Nastaviť úlohu

### 2.1 Vybrať typy úloh

**Menu:** _Úloha -> Vybrať úlohu_ (alebo tlačidlo **Vybrať úlohu** na paneli nástrojov či v pravom paneli)

Kliknite na dlaždicu **Magneto-statics**. Dlaždica **Electro-statics** sa zaškrtne automaticky a označí sa ako **Vyžadovaná**, pretože magnetické pole sa počíta z prúdovej hustoty, ktorú vytvára iba úloha elektrostatiky. **Poradie riešenia** zobrazené pod dlaždicami je **Electro-statics -> Magneto-statics**. **Modal analysis** je označená ako **Nekompatibilná**. Kliknite na **OK**.

![Vybrať úlohu](image-EM-Select_problem.png)

Ani jeden z typov úloh nemá časový riešič, preto v záložke **Úloha** netreba nič nastavovať.

### 2.2 Priradiť materiál

Všetky celky modelu musia mať priradený materiál, povrchy rovnako ako objem. Inak sa riešič odmietne spustiť s chybou **Celok ... nemá priradený materiál.**

1. V **strome modelu** kliknite na **Surface 1** a potom so stlačeným klávesom _Shift_ kliknite na **Volume 1**, čím vyberiete všetky celky.
2. Otvorte záložku **Materiál** na pravej strane hlavného okna.
3. Zaškrtnite **Copper** (meď).

![Materiál](image-EM-Material.png)

Vyberte **Copper** v zozname a zobrazia sa jeho vlastnosti. Elektrostatika potrebuje tri z nich:

| Vlastnosť | Hodnota pre meď | Použitie |
|---|---|---|
| Relative permittivity (relatívna permitivita) | `1` | určuje elektrické pole |
| Electrical conductivity (elektrická vodivosť) | `5,95948e+07` `[S/m]` | prevádza pole na prúdovú hustotu |
| Density (hustota) | `8 960` `[kg/m^3]` | musí byť zadaná, nikdy sa nečíta |

Magnetostatika nepotrebuje žiadnu materiálovú vlastnosť: pracuje vo voľnom priestore a preberá iba prúdovú hustotu.

### 2.3 Priradiť okrajové podmienky

Jediná okrajová podmienka, vďaka ktorej je úloha riešiteľná, je **Electric potential** (elektrický potenciál). Potenciál je určený iba až na aditívnu konštantu, preto musí byť predpísaný aspoň jeden, a aby tiekol prúd, sú potrebné dve rôzne hodnoty. Priraďte ich **povrchovým** celkom:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Pre každý celok: vyberte ho v **strome modelu**, otvorte záložku **Okrajové podmienky**, zaškrtnite **Electric potential**, vyberte podmienku, aby sa jej hodnota zobrazila v dolnej časti záložky, potom na hodnotu dvakrát kliknite, napíšte novú a potvrďte kliknutím na prázdnu plochu záložky. Novo priradený potenciál začína na hodnote `1` `[V]`.

![Okrajové podmienky](image-EM-Boundary_conditions.png)

Nepriraďujte **Charge density** (hustotu náboja). Vodič s predpísanými potenciálmi na koncoch nenesie žiadny priestorový náboj a potenciál je potom medzi oboma koncami priamka.

Magnetostatika nemá žiadne vlastné okrajové, počiatočné ani environmentálne podmienky. Podmienky **Electric potential** a **Charge density** v zozname patria úlohe elektrostatiky a na magnetické pole pôsobia prostredníctvom prúdovej hustoty.

### 2.4 Predpovedať výsledok

Pred riešením si vypočítajte, čo by mal riešič oznámiť. Čísla vyplývajú z Ohmovho zákona pre rovnomernú tyč dĺžky `L` = 0,1 `[m]` a prierezu `A` = 1e-4 `[m^2]` pri rozdiele potenciálov `U` = 0,01 `[V]` s vodivosťou medi `sigma` = 5,95948e7 `[S/m]`:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

V blízkosti povrchu v strede dlhej steny je hustota magnetického toku rádovo rovnaká ako pri kruhovom vodiči s polomerom `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Keďže prierez je štvorcový a nie kruhový, vypočítaná hodnota je o niečo nižšia.

Prúd je veľký, pretože plná medená tyč je výborný vodič a `0,01` `[V]` na nej je prakticky skrat. Elektrostatický model bez problémov vypočíta aj situácie, ktoré by skutočnú súčiastku zničili.

## 3. Vyriešiť úlohu

**Menu:** _Riešenie -> Spustiť riešič_

Pred spustením riešiča musí byť model uložený. Model, ktorý už bol raz uložený, sa uloží automaticky. Potom sa zobrazí dialóg **Spustiť riešič**.

![Spustiť riešič](image-EM-Start_solver.png)

Dialóg vypíše tri upozornenia: **Electro-statics: Nie je priradená žiadna implicitná okrajová podmienka.**, **Magneto-statics: Nie je priradená žiadna explicitná okrajová podmienka.** a **Magneto-statics: Nie je priradená žiadna implicitná okrajová podmienka.** Pre toto nastavenie sú očakávané: použité sú iba explicitné potenciály a magnetostatika nepotrebuje žiadnu okrajovú podmienku. Kliknutím na **OK** spustíte riešič.

Riešič beží na pozadí a jeho výstup sa zobrazuje v záložke **Výstup procesu** pod 3D oblasťou. Obe úlohy sa riešia jedna po druhej: najprv úloha elektrostatiky, ktorá vypíše štatistiku elektrického potenciálu, elektrického poľa, prúdovej hustoty, elektrickej energie, elektrickej rezistivity a Joulovho tepla, potom úloha magnetostatiky, ktorá vyhodnotí Biotov-Savartov integrál pre 1693 prvkov nesúcich prúd v 517 uzloch a vypíše štatistiku magnetického poľa. Výpočet je dokončený, keď výstup končí riadkom **SOLVER - END**; na tejto sieti trvá menej ako sekundu.

![Výstup procesu](image-EM-Process_output.png)

Hodnoty vypísané úlohou elektrostatiky zodpovedajú predpovedi z kroku 2.4: medián elektrického poľa je `0,1` `[V/m]`, prúdová hustota `5,95948e+06` `[A/m^2]`, elektrická rezistivita `1,678e-08` `[V*m/A]` a Joulovo teplo `595948` `[W/m^3]`. Minimum týchto prvkových premenných je `0`, pretože povrchové prvky povrchu s nulovou hrúbkou nenesú žiadny prúd. Maximum magnetického poľa je `0,0205` `[T]`.

Výstup posledného výpočtu si môžete neskôr pozrieť cez **Menu:** _Výkaz -> Log súbor riešiča_.

Ak **Magnetic field** (magnetické pole) vyjde nulové a výpis upozorňuje, že žiadny prvok nenesie prúd, skontrolujte, či sa oba potenciály líšia a či má materiál elektrickú vodivosť.

## 4. Spracovať výsledky

Výsledky sa v záložke **Výsledky** aplikujú na celky vybraté v **strome modelu**. Vráťte sa na záložku **Model** pod 3D oblasťou, zrušte zaškrtnutie **Povrchy**, zaškrtnite **Objemy** a vyberte **Volume 1**. Otvorte záložku **Výsledky**. Rozbaľovacia ponuka hore obsahuje vypočítané premenné:

- **Electric potential - Skalár** (elektrický potenciál)
- **Electric field - Vektor [3]** (elektrické pole)
- **Current density - Vektor [3]** (prúdová hustota)
- **Electric energy - Skalár** (elektrická energia)
- **Electrical resistivity - Skalár** (elektrická rezistivita)
- **Joule heat - Skalár** (Joulovo teplo)
- **Magnetic field - Vektor [3]** (magnetické pole)

Každá premenná si uchováva vlastné nastavenia zobrazenia, preto zaškrtnite **Farebná mapa** a **Zobraziť legendu** pri každej premennej, ktorú chcete vidieť, a pri prepnutí na inú premennú zrušte zaškrtnutie **Zobraziť legendu**, aby sa v 3D oblasti nezobrazovalo viac legiend.

### 4.1 Elektrický potenciál

Vyberte **Electric potential - Skalár**, zaškrtnite **Farebná mapa** a **Zobraziť legendu**.

Potenciál klesá lineárne z `10` `[mV]` na konci **Supply** na `0` na konci **Ground**, s rovnými ekvipotenciálnymi rovinami kolmými na os tyče. Akékoľvek zakrivenie v tejto rovnomernej tyči by znamenalo, že sieť nie je prepojená podľa očakávania.

![Elektrický potenciál](image-EM-Electric_potential.png)

### 4.2 Elektrické pole, prúdová hustota, rezistivita a Joulovo teplo

Ostatné premenné vyberte rovnakým spôsobom. **Electric field** a **Current density** sú vektorové premenné počítané na prvkoch, preto je každý prvok vykreslený jednou farbou. Obe sú hustotami a nezávisia od veľkosti prvku, takže farebný rozsah siaha po `0,1` `[V/m]` a `5,95948e+06` `[A/m^2]`, ako bolo predpovedané v kroku 2.4. Tyč je zafarbená rovnomerne, keďže prúd preteká jej prierezom rovnomerne.

**Electrical resistivity** je najrýchlejšia kontrola, či sa materiál dostal k prvkom. Na každom prvku má hodnotu `1/5,95948e7` = `1,678e-8` `[V*m/A]` bez ohľadu na pole. **Joule heat** je hustota strateného výkonu `sigma * E^2` = `5,95948e5` `[W/m^3]`; po vynásobení objemom tyče (`1e-5` `[m^3]`) dáva `5,96` `[W]` z kroku 2.4. Ak ju chcete použiť v tepelnej analýze, pridajte v dialógu **Vybrať úlohu** za **Electro-statics** úlohu **Heat transfer**; pozrite tutoriál **Multifyzika**.

### 4.3 Magnetické pole

Vyberte **Magnetic field - Vektor [3]**. Ukladá sa v uzloch, takže každý uzol má hodnotu a vykreslenie je hladké. Zaškrtnite **Farebná mapa** a **Zobraziť legendu**. Farebný rozsah je približne od `3,6e-8` `[T]` do `0,0205` `[T]`.

![Magnetické pole](image-EM-Magnetic_field.png)

Čo očakávať:

- Pole **obieha okolo tyče**, kolmo na prúd, v zmysle pravidla pravej ruky.
- Na **osi je nulové** (modrá v strede koncových stien) a rastie smerom k povrchu, kde je najväčšie, pozdĺž stredu dlhých stien.
- **Pri koncoch** tyče je **slabšie** než v strede. Model obsahuje iba samotnú tyč, takže prúd sa na jednom konci objaví a na druhom zmizne; prívody, ktoré by slučku uzavreli, chýbajú. Výsledkom je iba pole modelovaného vodiča.
- Najväčšia hodnota `20,5` `[mT]` je asi o 15 % nižšia než `24` `[mT]` odhadnutých v kroku 2.4 pre kruhový vodič, pretože štvorcový prierez umiestňuje veľkú časť prúdu ďalej od povrchu než kruhový.

### 4.4 Vektorové pole

Vektorové pole vykresľuje vektorovú premennú ako šípky, čím ukáže obiehanie magnetického poľa.

**Menu:** _Geometria -> Vektorové pole -> Vytvoriť vektorové pole_

V dialógu **Editor vektorového poľa** vyberte **Volume 1** v zozname **Model** a **Magnetic field** v zozname **Premenné** (obsahuje vektorové premenné celku: **Electric field**, **Current density** a **Magnetic field**), ponechajte zaškrtnuté **3D vektorové pole** a kliknite na **OK**.

![Vytvoriť vektorové pole](image-EM-Create_vector_field.png)

Vektorové pole sa pridá do **stromu modelu** pod **Vektorové polia**. Zrušte zaškrtnutie **Objemy**, zaškrtnite **Vektorové polia** a vyberte **Magnetic field**. Zaškrtnite **Farebná mapa** a **Hroty šípiek** (v časti **Možnosti zobrazenia** pod stromom) a ak sú šípky príliš veľké, zmenšite hodnotu **Mierka deformácie a šípok**.

![Vektorové pole magnetického poľa](image-EM-Magnetic_vector_field.png)

Rovnakým postupom s premennou **Current density** zobrazíte smer prúdu, od konca **Supply** ku koncu **Ground**.

## 5. Vytvoriť správu

Najprv uveďte 3D oblasť do stavu, ktorý chcete zverejniť, pretože správa obsahuje jej obrázok: zaškrtnite iba **Objemy** (zrušte zaškrtnutie **Vektorové polia**), vyberte **Volume 1** a zobrazte premennú, ktorú chcete predstaviť, tu **Magnetic field** s **Farebná mapa** a **Zobraziť legendu**.

**Menu:** _Výkaz -> Vytvoriť správu_

Softvér vie vytvárať správy vo viacerých formátoch (HTML, Markdown, ODT a PDF), všetky sú predvolene zaškrtnuté. Tentoraz stačí vytvoriť iba dokument **PDF**, preto zrušte zaškrtnutie všetkých formátov okrem **Portable Document Format(PDF)** a kliknite na **Ok**.

![Vytvoriť správu](image-EM-Create_report.png)

Po vytvorení správy sa zobrazí hlásenie **Documents have been generated.** (Dokumenty boli vytvorené). Zatvorte ho kliknutím na **OK**.

![Správa vytvorená](image-EM-Create_report-done.png)

Vytvorené dokumenty sa nezobrazia automaticky. Zobrazíte ich v záložke **Dokumenty** na ľavej strane hlavného okna, kde sú uvedené pod názvom modelu (**Bar**): správa (**Bar.pdf**) v časti **Dokumenty** a obrázok 3D oblasti použitý v správe (**Bar-00000001.png**) v časti **Obrázky**. Dokument, ktorý chcete zobraziť, otvoríte dvojklikom.

![Strom dokumentov](image-EM-Document_tree.png)

Ponuka **Výkaz** obsahuje aj špecifickejšie zobrazenia, ktoré možno použiť popri správe: **Štatistika modelu**, **Log súbor riešiča**, **Konvergencia riešiča** a **Monitorovacie body**.

## 6. Riešenie problémov

| Príznak | Príčina |
|---|---|
| **Celok ... nemá priradený materiál.** pri spustení riešiča | materiál musí byť priradený každému celku, povrchom rovnako ako objemu |
| Riešenie elektrostatiky nekonverguje | nikde nie je priradená podmienka **Electric potential** |
| Celá tyč je na jednom potenciáli | bol priradený iba jeden potenciál alebo majú oba rovnakú hodnotu |
| **Celok má priradený materiál, ktorý neobsahuje poźadované vlastnosti.** | materiálu chýba relatívna permitivita, elektrická vodivosť alebo hustota |
| Potenciál je nulový všade okrem predpísaných stien | celok má nulovú relatívnu permitivitu, takže nemá tuhosť |
| Elektrická rezistivita je všade nulová | elektrická vodivosť je nulová, takže netečie žiadny prúd |
| Magnetické pole je všade nulové | žiadna prúdová hustota: potenciály sú rovnaké alebo materiál nemá elektrickú vodivosť |
| **Electro-statics** nemožno odznačiť samostatne | očakávané, **Magneto-statics** ju vyžaduje |
| Magnetické pole je na koncoch tyče slabšie | očakávané, prúdová dráha je otvorená, pozrite 4.3 |

## 7. Ako pokračovať

- Teoretické manuály **Elektrostatika** a **Magnetostatika** opisujú rovnice, každý vstup a obmedzenia oboch riešičov a ukazujú, ako sa kontroluje magnetické pole mimo vodiča.
- Tutoriál **Multifyzika** spája **Electro-statics** s **Heat transfer** a **Stress analysis** a ukazuje tepelný účinok prúdu.
- Hodnoty v bode možno odčítať pomocou **monitorovacích bodov**, ktoré sa definujú cez **Menu:** _Úloha -> Definovať monitorovacie body_ a zobrazia cez **Menu:** _Výkaz -> Monitorovacie body_.
- Magnetické pole možno zobraziť aj v priestore okolo vodiča, ak sa oblasť vzduchu zosieťuje ako samostatný objemový celok s materiálom bez elektrickej vodivosti; pozrite časť **Výsledky a záznamy** v manuáli **Magnetostatika**.
