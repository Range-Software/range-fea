# Elektrostatika a magnetostatika

Tento tutoriál ukazuje celý postup analýzy typu **Electro-statics** (elektrostatika) a **Magneto-statics** (magnetostatika), od prázdného modelu až po zprávu: měděná tyč se připojí na malé napětí, vypočítá se proud, který jí protéká, a vyhodnotí se magnetické pole tohoto proudu.

Tyto dva typy úloh vždy pracují jako dvojice. **Electro-statics** počítá elektrický potenciál, elektrické pole, proudovou hustotu a Jouleovo teplo. **Magneto-statics** převezme proudovou hustotu a pomocí Biotova-Savartova zákona vyhodnotí magnetické pole, které vytváří. Na pořadí záleží, proto se úloha elektrostatiky řeší vždy jako první.

Postup:

1. Vytvořit geometrii
2. Nastavit úlohu
3. Vyřešit úlohu
4. Zpracovat výsledky
5. Vytvořit zprávu

Tyč je dlouhá `0,1` `[m]` a má čtvercový průřez `0,01` `[m]` krát `0,01` `[m]`. S těmito rozměry lze ruční výpočty na konci nastavení snadno sledovat.

_Poznámka: Číselná pole používají oddělovač desetinných míst vašeho systému, např. `0,01` místo `0.01` v systému s desetinnou čárkou. Snímky obrazovky v tomto tutoriálu byly pořízeny v takovém systému._

## 1. Vytvořit geometrii

### 1.1 Vytvořit nový model

**Menu:** _Soubor -> Nový model_

Jako název modelu zadejte **Bar** (popis je nepovinný) a klikněte na **OK**.

![Nový model](image-EM-New_model.png)

Protože nově vytvořený model nemá přiřazenu žádnou úlohu, zobrazí se dialog **Vybrat úlohu**. Klikněte na **Prozatím přeskočit**; úloha se vybere v [kroku 2](#2-nastavit-úlohu), až bude geometrie hotová.

### 1.2 Nakreslit tyč

**Menu:** _Geometrie -> Kreslit -> Nakreslit kvádr_

Na pravé straně hlavního okna se zobrazí panel **Kreslit objekt**. Hodnoty nastavte tak, aby tyč ležela podél osy X:

| Vlastnost | Hodnota |
|---|---|
| Poloha | 0;0;0 |
| Velikost X | 0,1 |
| Velikost Y | 0,01 |
| Velikost Z | 0,01 |
| Dělení X | 10 |
| Dělení Y | 1 |
| Dělení Z | 1 |

Hodnotu změníte tak, že na ni dvakrát kliknete, napíšete novou a stisknete _Enter_. Ponechte zaškrtnuté **Sloučit blízké uzly**, klikněte na **OK** a potom otázku **Kreslit objekty?** potvrďte tlačítkem **Ano**.

![Nakreslit kvádr](image-EM-Draw_hexahedron.png)

Tyč se do modelu přidá jako jedna **povrchová** entita tvořená čtyřúhelníkovými prvky. Rozměry tyče se zobrazí ve 3D oblasti.

### 1.3 Označit stěny

Okrajové podmínky lze přiřadit pouze entitám a v tuto chvíli patří všechny stěny tyče téže **povrchové** entitě. Rozdělte ji na logické povrchy **označením**:

**Menu:** _Geometrie -> Povrch -> Označit povrch_

Nic není vybráno, proto je předvolena možnost **Automaticky označit všechny entity**. Ponechte **Úhel oddělení** `45` a klikněte na **Ok**. Stěny se seskupí podle úhlu, čímž vznikne jedna entita pro každou ze šesti stěn tyče.

![Označit povrch](image-EM-Mark_surface_dialog.png)

Ve **stromu modelu** rozbalte skupinu **Povrchy**. Čtyři dlouhé stěny (**Surface 1** až **Surface 4**) se skládají z deseti prvků, dvě koncové stěny (**Surface 5** a **Surface 6**) z jediného prvku. Právě koncové stěny ponesou elektrický potenciál, proto je přejmenujte dvojklikem na jejich názvy ve **stromu modelu**:

- **Surface 6**, stěna v `x = 0`, na **Ground**
- **Surface 5**, stěna v `x = 0.1`, na **Supply**

_Poznámka: Pokud si nejste jisti, o kterou stěnu jde, vyberte entitu ve **stromu modelu** a zvýrazní se ve 3D oblasti. Na tom, která z nich je která, výsledek nezávisí, závisí na tom pouze znaménko směru proudu._

### 1.4 Vygenerovat objemovou síť

Oba typy úloh se řeší na objemové síti.

**Menu:** _Geometrie -> Objem -> Generovat čtyřstěnnou síť_

Předvyplněné hodnoty v dialogu **Generovat 3D síť** (generátor sítě **Range**, **lineární** prvky a **Maximální objem prvku** `1e-08` `[m^3]`) postačí. Klikněte na **OK**.

![Generovat 3D síť](image-EM-Generate_mesh_dialog.png)

Po dokončení generování sítě se ve **stromu modelu** objeví nová skupina **Objemy** s entitou **Volume 1**. S předvyplněnými hodnotami se objem skládá z 1693 čtyřstěnů a 517 uzlů. Hlášení o téměř plochých prvcích v záložce **Výstup aplikace** je upozornění generátoru sítě na kvalitu a u této jednoduché tyče je lze ignorovat.

### 1.5 Uložit model

**Menu:** _Soubor -> Uložit model_

Dialog **Uložit model** nabídne název souboru **Bar.json** a složku **data**. Potvrďte kliknutím na **Uložit**.

## 2. Nastavit úlohu

### 2.1 Vybrat typy úloh

**Menu:** _Úloha -> Vybrat úlohu_ (nebo tlačítko **Vybrat úlohu** na panelu nástrojů či v pravém panelu)

Klikněte na dlaždici **Magneto-statics**. Dlaždice **Electro-statics** se zaškrtne automaticky a označí se jako **Vyžadována**, protože magnetické pole se počítá z proudové hustoty, kterou vytváří pouze úloha elektrostatiky. **Pořadí řešení** zobrazené pod dlaždicemi je **Electro-statics -> Magneto-statics**. **Modal analysis** je označena jako **Nekompatibilní**. Klikněte na **OK**.

![Vybrat úlohu](image-EM-Select_problem.png)

Ani jeden z typů úloh nemá časový řešič, proto v záložce **Úloha** není třeba nic nastavovat.

### 2.2 Přiřadit materiál

Všechny entity modelu musí mít přiřazen materiál, povrchy stejně jako objem. Jinak se řešič odmítne spustit s chybou **Entita ... nemá přiřazený materiál.**

1. Ve **stromu modelu** klikněte na **Surface 1** a potom se stisknutou klávesou _Shift_ klikněte na **Volume 1**, čímž vyberete všechny entity.
2. Otevřete záložku **Materiál** na pravé straně hlavního okna.
3. Zaškrtněte **Copper** (měď).

![Materiál](image-EM-Material.png)

Vyberte **Copper** v seznamu a zobrazí se jeho vlastnosti. Elektrostatika potřebuje tři z nich:

| Vlastnost | Hodnota pro měď | Použití |
|---|---|---|
| Relative permittivity (relativní permitivita) | `1` | určuje elektrické pole |
| Electrical conductivity (elektrická vodivost) | `5,95948e+07` `[S/m]` | převádí pole na proudovou hustotu |
| Density (hustota) | `8 960` `[kg/m^3]` | musí být zadána, nikdy se nečte |

Magnetostatika nepotřebuje žádnou materiálovou vlastnost: pracuje ve volném prostoru a přebírá pouze proudovou hustotu.

### 2.3 Přiřadit okrajové podmínky

Jediná okrajová podmínka, díky níž je úloha řešitelná, je **Electric potential** (elektrický potenciál). Potenciál je určen pouze až na aditivní konstantu, proto musí být předepsán alespoň jeden, a aby tekl proud, jsou potřeba dvě různé hodnoty. Přiřaďte je **povrchovým** entitám:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Pro každou entitu: vyberte ji ve **stromu modelu**, otevřete záložku **Okrajové podmínky**, zaškrtněte **Electric potential**, vyberte podmínku, aby se její hodnota zobrazila v dolní části záložky, potom na hodnotu dvakrát klikněte, napište novou a potvrďte kliknutím na prázdnou plochu záložky. Nově přiřazený potenciál začíná na hodnotě `1` `[V]`.

![Okrajové podmínky](image-EM-Boundary_conditions.png)

Nepřiřazujte **Charge density** (hustotu náboje). Vodič s předepsanými potenciály na koncích nenese žádný prostorový náboj a potenciál je pak mezi oběma konci přímka.

Magnetostatika nemá žádné vlastní okrajové, počáteční ani environmentální podmínky. Podmínky **Electric potential** a **Charge density** v seznamu patří úloze elektrostatiky a na magnetické pole působí prostřednictvím proudové hustoty.

### 2.4 Předpovědět výsledek

Před řešením si spočítejte, co by měl řešič oznámit. Čísla vyplývají z Ohmova zákona pro rovnoměrnou tyč délky `L` = 0,1 `[m]` a průřezu `A` = 1e-4 `[m^2]` při rozdílu potenciálů `U` = 0,01 `[V]` s vodivostí mědi `sigma` = 5,95948e7 `[S/m]`:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

V blízkosti povrchu uprostřed dlouhé stěny je hustota magnetického toku řádově stejná jako u kruhového vodiče o poloměru `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Protože průřez je čtvercový a ne kruhový, vypočtená hodnota je o něco nižší.

Proud je velký, protože plná měděná tyč je výborný vodič a `0,01` `[V]` na ní je prakticky zkrat. Elektrostatický model bez problémů spočítá i situace, které by skutečnou součást zničily.

## 3. Vyřešit úlohu

**Menu:** _Řešení -> Spustit řešič_

Před spuštěním řešiče musí být model uložen. Model, který už byl jednou uložen, se uloží automaticky. Poté se zobrazí dialog **Spustit řešič**.

![Spustit řešič](image-EM-Start_solver.png)

Dialog vypíše tři upozornění: **Electro-statics: Není přiřazena žádná implicitní okrajová podmínka.**, **Magneto-statics: Není přiřazena žádná explicitní okrajová podmínka.** a **Magneto-statics: Není přiřazena žádná implicitní okrajová podmínka.** Pro toto nastavení jsou očekávaná: použity jsou pouze explicitní potenciály a magnetostatika nepotřebuje žádnou okrajovou podmínku. Kliknutím na **OK** spustíte řešič.

Řešič běží na pozadí a jeho výstup se zobrazuje v záložce **Výstup procesu** pod 3D oblastí. Obě úlohy se řeší jedna po druhé: nejprve úloha elektrostatiky, která vypíše statistiku elektrického potenciálu, elektrického pole, proudové hustoty, elektrické energie, elektrické rezistivity a Jouleova tepla, potom úloha magnetostatiky, která vyhodnotí Biotův-Savartův integrál pro 1693 prvků nesoucích proud v 517 uzlech a vypíše statistiku magnetického pole. Výpočet je dokončen, když výstup končí řádkem **SOLVER - END**; na této síti trvá méně než sekundu.

![Výstup procesu](image-EM-Process_output.png)

Hodnoty vypsané úlohou elektrostatiky odpovídají předpovědi z kroku 2.4: medián elektrického pole je `0,1` `[V/m]`, proudová hustota `5,95948e+06` `[A/m^2]`, elektrická rezistivita `1,678e-08` `[V*m/A]` a Jouleovo teplo `595948` `[W/m^3]`. Minimum těchto prvkových proměnných je `0`, protože povrchové prvky povrchu s nulovou tloušťkou nenesou žádný proud. Maximum magnetického pole je `0,0205` `[T]`.

Výstup posledního výpočtu si můžete později prohlédnout přes **Menu:** _Zprávy -> Log soubor řešiče_.

Pokud **Magnetic field** (magnetické pole) vyjde nulové a výpis upozorňuje, že žádný prvek nenese proud, zkontrolujte, zda se oba potenciály liší a zda má materiál elektrickou vodivost.

## 4. Zpracovat výsledky

Výsledky se v záložce **Výsledky** aplikují na entity vybrané ve **stromu modelu**. Vraťte se na záložku **Model** pod 3D oblastí, zrušte zaškrtnutí **Povrchy**, zaškrtněte **Objemy** a vyberte **Volume 1**. Otevřete záložku **Výsledky**. Rozbalovací nabídka nahoře obsahuje vypočtené proměnné:

- **Electric potential - Skalár** (elektrický potenciál)
- **Electric field - Vektor [3]** (elektrické pole)
- **Current density - Vektor [3]** (proudová hustota)
- **Electric energy - Skalár** (elektrická energie)
- **Electrical resistivity - Skalár** (elektrická rezistivita)
- **Joule heat - Skalár** (Jouleovo teplo)
- **Magnetic field - Vektor [3]** (magnetické pole)

Každá proměnná si uchovává vlastní nastavení zobrazení, proto zaškrtněte **Barevná mapa** a **Zobrazit legendu** u každé proměnné, kterou chcete vidět, a při přepnutí na jinou proměnnou zrušte zaškrtnutí **Zobrazit legendu**, aby se ve 3D oblasti nezobrazovalo více legend.

### 4.1 Elektrický potenciál

Vyberte **Electric potential - Skalár**, zaškrtněte **Barevná mapa** a **Zobrazit legendu**.

Potenciál klesá lineárně z `10` `[mV]` na konci **Supply** na `0` na konci **Ground**, s rovnými ekvipotenciálními rovinami kolmými na osu tyče. Jakékoli zakřivení v této rovnoměrné tyči by znamenalo, že síť není propojena podle očekávání.

![Elektrický potenciál](image-EM-Electric_potential.png)

### 4.2 Elektrické pole, proudová hustota, rezistivita a Jouleovo teplo

Ostatní proměnné vyberte stejným způsobem. **Electric field** a **Current density** jsou vektorové proměnné počítané na prvcích, proto je každý prvek vykreslen jednou barvou. Obě jsou hustotami a nezávisí na velikosti prvku, takže barevný rozsah sahá po `0,1` `[V/m]` a `5,95948e+06` `[A/m^2]`, jak bylo předpovězeno v kroku 2.4. Tyč je obarvena rovnoměrně, protože proud protéká jejím průřezem rovnoměrně.

**Electrical resistivity** je nejrychlejší kontrola, zda se materiál dostal k prvkům. Na každém prvku má hodnotu `1/5,95948e7` = `1,678e-8` `[V*m/A]` bez ohledu na pole. **Joule heat** je hustota ztrátového výkonu `sigma * E^2` = `5,95948e5` `[W/m^3]`; po vynásobení objemem tyče (`1e-5` `[m^3]`) dává `5,96` `[W]` z kroku 2.4. Chcete-li ji použít v tepelné analýze, přidejte v dialogu **Vybrat úlohu** za **Electro-statics** úlohu **Heat transfer**; viz tutoriál **Multifyzika**.

### 4.3 Magnetické pole

Vyberte **Magnetic field - Vektor [3]**. Ukládá se v uzlech, takže každý uzel má hodnotu a vykreslení je hladké. Zaškrtněte **Barevná mapa** a **Zobrazit legendu**. Barevný rozsah je přibližně od `3,6e-8` `[T]` do `0,0205` `[T]`.

![Magnetické pole](image-EM-Magnetic_field.png)

Co očekávat:

- Pole **obíhá kolem tyče**, kolmo na proud, ve smyslu pravidla pravé ruky.
- Na **ose je nulové** (modrá uprostřed koncových stěn) a roste směrem k povrchu, kde je největší, podél středu dlouhých stěn.
- **U konců** tyče je **slabší** než uprostřed. Model obsahuje pouze samotnou tyč, takže proud se na jednom konci objeví a na druhém zmizí; přívody, které by smyčku uzavřely, chybí. Výsledkem je pouze pole modelovaného vodiče.
- Největší hodnota `20,5` `[mT]` je asi o 15 % nižší než `24` `[mT]` odhadnutých v kroku 2.4 pro kruhový vodič, protože čtvercový průřez umisťuje velkou část proudu dále od povrchu než kruhový.

### 4.4 Vektorové pole

Vektorové pole vykresluje vektorovou proměnnou jako šipky, čímž ukáže obíhání magnetického pole.

**Menu:** _Geometrie -> Vektorové pole -> Vytvořit vektorové pole_

V dialogu **Editor vektorového pole** vyberte **Volume 1** v seznamu **Model** a **Magnetic field** v seznamu **Proměnné** (obsahuje vektorové proměnné entity: **Electric field**, **Current density** a **Magnetic field**), ponechte zaškrtnuté **3D vektorové pole** a klikněte na **OK**.

![Vytvořit vektorové pole](image-EM-Create_vector_field.png)

Vektorové pole se přidá do **stromu modelu** pod **Vektorová pole**. Zrušte zaškrtnutí **Objemy**, zaškrtněte **Vektorová pole** a vyberte **Magnetic field**. Zaškrtněte **Barevná mapa** a **Hroty šipek** (v části **Možnosti zobrazení** pod stromem) a jsou-li šipky příliš velké, zmenšete hodnotu **Měřítko deformace a šipek**.

![Vektorové pole magnetického pole](image-EM-Magnetic_vector_field.png)

Stejným postupem s proměnnou **Current density** zobrazíte směr proudu, od konce **Supply** ke konci **Ground**.

## 5. Vytvořit zprávu

Nejprve uveďte 3D oblast do stavu, který chcete zveřejnit, protože zpráva obsahuje její obrázek: zaškrtněte pouze **Objemy** (zrušte zaškrtnutí **Vektorová pole**), vyberte **Volume 1** a zobrazte proměnnou, kterou chcete představit, zde **Magnetic field** s **Barevná mapa** a **Zobrazit legendu**.

**Menu:** _Zprávy -> Vytvořit zprávu_

Software umí vytvářet zprávy ve více formátech (HTML, Markdown, ODT a PDF), všechny jsou ve výchozím stavu zaškrtnuté. Tentokrát stačí vytvořit pouze dokument **PDF**, proto zrušte zaškrtnutí všech formátů kromě **Portable Document Format(PDF)** a klikněte na **Ok**.

![Vytvořit zprávu](image-EM-Create_report.png)

Po vytvoření zprávy se zobrazí hlášení **Documents have been generated.** (Dokumenty byly vytvořeny). Zavřete je kliknutím na **OK**.

![Zpráva vytvořena](image-EM-Create_report-done.png)

Vytvořené dokumenty se nezobrazí automaticky. Zobrazíte je v záložce **Dokumenty** na levé straně hlavního okna, kde jsou uvedeny pod názvem modelu (**Bar**): zpráva (**Bar.pdf**) v části **Dokumenty** a obrázek 3D oblasti použitý ve zprávě (**Bar-00000001.png**) v části **Obrázky**. Dokument, který chcete zobrazit, otevřete dvojklikem.

![Strom dokumentů](image-EM-Document_tree.png)

Nabídka **Zprávy** obsahuje i specifičtější zobrazení, která lze použít vedle zprávy: **Statistika modelu**, **Log soubor řešiče**, **Konvergence řešiče** a **Monitorovací body**.

## 6. Řešení problémů

| Příznak | Příčina |
|---|---|
| **Entita ... nemá přiřazený materiál.** při spuštění řešiče | materiál musí být přiřazen každé entitě, povrchům stejně jako objemu |
| Řešení elektrostatiky nekonverguje | nikde není přiřazena podmínka **Electric potential** |
| Celá tyč je na jednom potenciálu | byl přiřazen pouze jeden potenciál nebo mají oba stejnou hodnotu |
| **Entita má přiřazený materiál, který neobsahuje požadované vlastnosti.** | materiálu chybí relativní permitivita, elektrická vodivost nebo hustota |
| Potenciál je nulový všude kromě předepsaných stěn | entita má nulovou relativní permitivitu, takže nemá tuhost |
| Elektrická rezistivita je všude nulová | elektrická vodivost je nulová, takže neteče žádný proud |
| Magnetické pole je všude nulové | žádná proudová hustota: potenciály jsou stejné nebo materiál nemá elektrickou vodivost |
| **Electro-statics** nelze odznačit samostatně | očekávané, **Magneto-statics** ji vyžaduje |
| Magnetické pole je na koncích tyče slabší | očekávané, dráha proudu je otevřená, viz 4.3 |

## 7. Jak pokračovat

- Teoretické příručky **Elektrostatika** a **Magnetostatika** popisují rovnice, každý vstup a omezení obou řešičů a ukazují, jak se kontroluje magnetické pole mimo vodič.
- Tutoriál **Multifyzika** spojuje **Electro-statics** s **Heat transfer** a **Stress analysis** a ukazuje tepelný účinek proudu.
- Hodnoty v bodě lze odečíst pomocí **monitorovacích bodů**, které se definují přes **Menu:** _Úloha -> Definovat monitorovací body_ a zobrazí přes **Menu:** _Zprávy -> Monitorovací body_.
- Magnetické pole lze zobrazit i v prostoru kolem vodiče, pokud se oblast vzduchu zesíťuje jako samostatná objemová entita s materiálem bez elektrické vodivosti; viz část **Výsledky a záznamy** v příručce **Magnetostatika**.
