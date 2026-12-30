# Elektrostatyka i magnetostatyka

Ten samouczek pokazuje pełny przebieg analizy typu **Electro-statics** (elektrostatyka) i **Magneto-statics** (magnetostatyka), od pustego modelu do raportu: miedziany pręt zostaje podłączony do niewielkiego napięcia, obliczany jest płynący przez niego prąd, a następnie pole magnetyczne tego prądu.

Te dwa typy problemów zawsze działają w parze. **Electro-statics** oblicza potencjał elektryczny, pole elektryczne, gęstość prądu i ciepło Joule'a. **Magneto-statics** przejmuje gęstość prądu i za pomocą prawa Biota-Savarta oblicza wytwarzane przez nią pole magnetyczne. Kolejność ma znaczenie, dlatego zadanie elektrostatyki jest zawsze rozwiązywane jako pierwsze.

Kolejne kroki:

1. Utworzenie geometrii
2. Konfiguracja problemu
3. Rozwiązanie problemu
4. Analiza wyników
5. Utworzenie raportu

Pręt ma długość `0,1` `[m]` i kwadratowy przekrój `0,01` `[m]` na `0,01` `[m]`. Przy takich wymiarach łatwo prześledzić obliczenia ręczne na końcu konfiguracji.

_Uwaga: Pola liczbowe używają separatora dziesiętnego systemu, np. `0,01` zamiast `0.01` w systemie z przecinkiem dziesiętnym. Zrzuty ekranu w tym samouczku wykonano w takim systemie._

## 1. Utworzenie geometrii

### 1.1 Utwórz nowy model

**Menu:** _Plik -> Nowy model_

Jako nazwę modelu wpisz **Bar** (opis jest opcjonalny) i kliknij **OK**.

![Nowy model](image-EM-New_model.png)

Ponieważ nowo utworzony model nie ma przypisanego problemu, pojawia się okno dialogowe **Wybierz problem**. Kliknij **Pomiń na razie**; problem zostanie wybrany w [kroku 2](#2-konfiguracja-problemu), gdy geometria będzie gotowa.

### 1.2 Narysuj pręt

**Menu:** _Geometria -> Rysuj -> Rysuj sześciościan_

Po prawej stronie okna głównego wyświetlany jest panel **Rysuj obiekt**. Ustaw wartości tak, aby pręt leżał wzdłuż osi X:

| Właściwość | Wartość |
|---|---|
| Położenie | 0;0;0 |
| Rozmiar X | 0,1 |
| Rozmiar Y | 0,01 |
| Rozmiar Z | 0,01 |
| Podziały X | 10 |
| Podziały Y | 1 |
| Podziały Z | 1 |

Aby zmienić wartość, kliknij ją dwukrotnie, wpisz nową i naciśnij _Enter_. Pozostaw zaznaczone **Scal bliskie węzły**, kliknij **OK**, a następnie na pytanie **Narysować obiekty?** odpowiedz **Tak**.

![Rysuj sześciościan](image-EM-Draw_hexahedron.png)

Pręt zostaje dodany do modelu jako jedna encja **powierzchniowa** złożona z elementów czworokątnych. Wymiary pręta są wyświetlane w obszarze 3D.

### 1.3 Oznacz ściany

Warunki brzegowe można przypisywać tylko encjom, a w tej chwili wszystkie ściany pręta należą do tej samej encji **powierzchniowej**. Podziel ją na logiczne powierzchnie przez **oznaczanie**:

**Menu:** _Geometria -> Powierzchnia -> Oznacz powierzchnię_

Nic nie jest zaznaczone, dlatego domyślnie wybrana jest opcja **Oznacz automatycznie wszystkie encje**. Pozostaw **Kąt rozdzielenia** równy `45` i kliknij **OK**. Ściany zostają pogrupowane według kąta, co daje jedną encję dla każdej z sześciu ścian pręta.

![Oznacz powierzchnię](image-EM-Mark_surface_dialog.png)

W **drzewie modelu** rozwiń grupę **Powierzchnie**. Cztery długie ściany (od **Surface 1** do **Surface 4**) składają się z dziesięciu elementów każda, a dwie ściany końcowe (**Surface 5** i **Surface 6**) z jednego elementu. To na ścianach końcowych zostanie zadany potencjał elektryczny, więc zmień ich nazwy, klikając je dwukrotnie w **drzewie modelu**:

- **Surface 6**, ściana w `x = 0`, na **Ground**
- **Surface 5**, ściana w `x = 0.1`, na **Supply**

_Uwaga: Jeśli nie masz pewności, która to ściana, zaznacz encję w **drzewie modelu**, aby podświetlić ją w obszarze 3D. To, która z nich jest która, nie ma znaczenia dla wyniku; zależy od tego tylko znak kierunku prądu._

### 1.4 Wygeneruj siatkę objętościową

Oba typy problemów są rozwiązywane na siatce objętościowej.

**Menu:** _Geometria -> Objętość -> Generuj siatkę czworościenną_

Wstępnie wypełnione wartości w oknie **Generuj siatkę 3D** (generator siatki **Range**, elementy **liniowe** i **Maksymalna objętość elementu** równa `1e-08` `[m^3]`) są wystarczające. Kliknij **OK**.

![Generuj siatkę 3D](image-EM-Generate_mesh_dialog.png)

Po zakończeniu generowania siatki w **drzewie modelu** pojawia się nowa grupa **Objętości** z encją **Volume 1**. Przy wstępnie wypełnionych wartościach objętość składa się z 1693 czworościanów i 517 węzłów. Komunikat o prawie płaskich elementach na zakładce **Wyjście aplikacji** jest ostrzeżeniem generatora siatki dotyczącym jakości i w przypadku tego prostego pręta można go zignorować.

### 1.5 Zapisz model

**Menu:** _Plik -> Zapisz model_

Okno **Zapisz model** proponuje nazwę pliku **Bar.json** i folder **data**. Kliknij **Zapisz**, aby zaakceptować.

## 2. Konfiguracja problemu

### 2.1 Wybierz typy problemów

**Menu:** _Problem -> Wybierz problem_ (albo przycisk **Wybierz problem** na pasku narzędzi lub w prawym panelu)

Kliknij kafelek **Magneto-statics**. Kafelek **Electro-statics** zostaje zaznaczony automatycznie i oznaczony jako **Wymagany**, ponieważ pole magnetyczne jest obliczane z gęstości prądu, którą wytwarza tylko zadanie elektrostatyki. **Kolejność rozwiązywania** pokazana pod kafelkami to **Electro-statics -> Magneto-statics**. **Modal analysis** jest oznaczony jako **Niezgodny**. Kliknij **OK**.

![Wybierz problem](image-EM-Select_problem.png)

Żaden z tych typów problemów nie ma solvera czasowego, więc na zakładce **Problem** nie trzeba niczego konfigurować.

### 2.2 Przypisz materiał

Wszystkie encje modelu muszą mieć przypisany materiał, zarówno powierzchnie, jak i objętość. W przeciwnym razie solver odmawia uruchomienia z błędem **Encja ... nie ma przypisanego materiału.**

1. W **drzewie modelu** kliknij **Surface 1**, a następnie z wciśniętym klawiszem _Shift_ kliknij **Volume 1**, aby zaznaczyć wszystkie encje.
2. Otwórz zakładkę **Materiał** po prawej stronie okna głównego.
3. Zaznacz **Copper** (miedź).

![Materiał](image-EM-Material.png)

Wybierz **Copper** na liście, aby zobaczyć jego właściwości. Elektrostatyka potrzebuje trzech z nich:

| Właściwość | Wartość dla miedzi | Zastosowanie |
|---|---|---|
| Relative permittivity (przenikalność względna) | `1` | wyznacza pole elektryczne |
| Electrical conductivity (przewodność elektryczna) | `5,95948e+07` `[S/m]` | przelicza pole na gęstość prądu |
| Density (gęstość) | `8 960` `[kg/m^3]` | musi być podana, nigdy nie jest odczytywana |

Magnetostatyka nie potrzebuje żadnej właściwości materiału: działa w próżni i przejmuje tylko gęstość prądu.

### 2.3 Przypisz warunki brzegowe

Jedynym warunkiem brzegowym, który czyni problem rozwiązywalnym, jest **Electric potential** (potencjał elektryczny). Potencjał jest określony tylko z dokładnością do stałej addytywnej, dlatego trzeba zadać co najmniej jeden, a do wywołania przepływu prądu potrzebne są dwie różne wartości. Przypisz je encjom **powierzchniowym**:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Dla każdej encji: zaznacz ją w **drzewie modelu**, otwórz zakładkę **Warunki brzegowe**, zaznacz **Electric potential**, wybierz warunek, aby jego wartość pojawiła się w dolnej części zakładki, a następnie kliknij wartość dwukrotnie, wpisz nową i kliknij pusty obszar zakładki, aby zatwierdzić. Nowo przypisany potencjał ma początkowo wartość `1` `[V]`.

![Warunki brzegowe](image-EM-Boundary_conditions.png)

Nie przypisuj **Charge density** (gęstości ładunku). Przewodnik z zadanymi potencjałami na końcach nie niesie ładunku przestrzennego, a potencjał jest wtedy linią prostą między oboma końcami.

Magnetostatyka nie ma własnych warunków brzegowych, początkowych ani otoczenia. Warunki **Electric potential** i **Charge density** na liście należą do zadania elektrostatyki i wpływają na pole magnetyczne poprzez gęstość prądu.

### 2.4 Przewidź wynik

Przed rozwiązaniem oblicz, co powinien podać solver. Liczby wynikają z prawa Ohma dla jednorodnego pręta o długości `L` = 0,1 `[m]` i przekroju `A` = 1e-4 `[m^2]` przy różnicy potencjałów `U` = 0,01 `[V]` i przewodności miedzi `sigma` = 5,95948e7 `[S/m]`:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

Przy powierzchni, w połowie długiej ściany, indukcja magnetyczna jest rzędu wartości dla okrągłego przewodnika o promieniu `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Ponieważ przekrój jest kwadratowy, a nie okrągły, obliczona wartość jest nieco niższa.

Prąd jest duży, ponieważ lity pręt miedziany jest doskonałym przewodnikiem, a `0,01` `[V]` na nim to praktycznie zwarcie. Model elektrostatyczny bez problemu obliczy sytuacje, które zniszczyłyby rzeczywistą część.

## 3. Rozwiązanie problemu

**Menu:** _Rozwiązanie -> Uruchom solver_

Przed uruchomieniem solvera model musi zostać zapisany. Model, który był już wcześniej zapisany, zostaje zapisany ponownie automatycznie. Następnie pojawia się okno **Uruchom solver**.

![Uruchom solver](image-EM-Start_solver.png)

Okno wyświetla trzy ostrzeżenia: **Electro-statics: Nie przypisano żadnego niejawnego warunku brzegowego.**, **Magneto-statics: Nie przypisano żadnego jawnego warunku brzegowego.** i **Magneto-statics: Nie przypisano żadnego niejawnego warunku brzegowego.** Dla tej konfiguracji są one oczekiwane: używane są tylko jawne potencjały, a magnetostatyka nie potrzebuje żadnego warunku brzegowego. Kliknij **OK**, aby uruchomić solver.

Solver działa w tle, a jego wyjście jest wyświetlane na zakładce **Wyjście procesu** pod obszarem 3D. Oba zadania są rozwiązywane jedno po drugim: najpierw zadanie elektrostatyki, które wypisuje statystyki potencjału elektrycznego, pola elektrycznego, gęstości prądu, energii elektrycznej, rezystywności elektrycznej i ciepła Joule'a, a potem zadanie magnetostatyki, które oblicza całkę Biota-Savarta dla 1693 komórek przewodzących prąd w 517 węzłach i wypisuje statystyki pola magnetycznego. Obliczenia są zakończone, gdy wyjście kończy się wierszem **SOLVER - END**; na tej siatce trwają krócej niż sekundę.

![Wyjście procesu](image-EM-Process_output.png)

Wartości wypisane przez zadanie elektrostatyki są zgodne z przewidywaniami z kroku 2.4: mediana pola elektrycznego wynosi `0,1` `[V/m]`, gęstość prądu `5,95948e+06` `[A/m^2]`, rezystywność elektryczna `1,678e-08` `[V*m/A]`, a ciepło Joule'a `595948` `[W/m^3]`. Minimum tych zmiennych elementowych wynosi `0`, ponieważ elementy powierzchni o zerowej grubości nie przewodzą prądu. Maksimum pola magnetycznego wynosi `0,0205` `[T]`.

Wyjście ostatnich obliczeń można później przejrzeć za pomocą **Menu:** _Raport -> Plik dziennika solvera_.

Jeśli **Magnetic field** (pole magnetyczne) wychodzi zerowe, a dziennik ostrzega, że żaden element nie przewodzi prądu, sprawdź, czy oba potencjały się różnią i czy materiał ma przewodność elektryczną.

## 4. Analiza wyników

Wyniki stosuje się na zakładce **Wyniki** do encji zaznaczonych w **drzewie modelu**. Wróć do zakładki **Model** pod obszarem 3D, usuń zaznaczenie **Powierzchnie**, zaznacz **Objętości** i wybierz **Volume 1**. Otwórz zakładkę **Wyniki**. Menu rozwijane u góry zawiera obliczone zmienne:

- **Electric potential - Skalar** (potencjał elektryczny)
- **Electric field - Wektor [3]** (pole elektryczne)
- **Current density - Wektor [3]** (gęstość prądu)
- **Electric energy - Skalar** (energia elektryczna)
- **Electrical resistivity - Skalar** (rezystywność elektryczna)
- **Joule heat - Skalar** (ciepło Joule'a)
- **Magnetic field - Wektor [3]** (pole magnetyczne)

Każda zmienna zachowuje własne ustawienia wyświetlania, dlatego zaznacz **Mapa kolorów** i **Pokaż legendę** dla każdej zmiennej, którą chcesz zobaczyć, a przy przełączaniu na inną zmienną usuń zaznaczenie **Pokaż legendę**, aby uniknąć kilku legend w obszarze 3D.

### 4.1 Potencjał elektryczny

Wybierz **Electric potential - Skalar**, zaznacz **Mapa kolorów** i **Pokaż legendę**.

Potencjał maleje liniowo od `10` `[mV]` na końcu **Supply** do `0` na końcu **Ground**, z płaszczyznami ekwipotencjalnymi prostopadłymi do osi pręta. Jakiekolwiek zakrzywienie w tym jednorodnym pręcie oznaczałoby, że siatka nie jest połączona zgodnie z oczekiwaniami.

![Potencjał elektryczny](image-EM-Electric_potential.png)

### 4.2 Pole elektryczne, gęstość prądu, rezystywność i ciepło Joule'a

Pozostałe zmienne wybierz w ten sam sposób. **Electric field** i **Current density** to zmienne wektorowe obliczane na elementach, dlatego każdy element jest rysowany jednym kolorem. Obie są gęstościami i nie zależą od rozmiaru elementu, więc zakres kolorów sięga `0,1` `[V/m]` i `5,95948e+06` `[A/m^2]`, jak przewidziano w kroku 2.4. Pręt jest zabarwiony jednolicie, ponieważ prąd płynie równomiernie przez jego przekrój.

**Electrical resistivity** to najszybszy sposób sprawdzenia, czy materiał dotarł do elementów. Na każdym elemencie wynosi `1/5,95948e7` = `1,678e-8` `[V*m/A]`, niezależnie od pola. **Joule heat** to gęstość mocy rozpraszanej `sigma * E^2` = `5,95948e5` `[W/m^3]`; pomnożona przez objętość pręta (`1e-5` `[m^3]`) daje `5,96` `[W]` z kroku 2.4. Aby wykorzystać ją w analizie cieplnej, w oknie **Wybierz problem** dodaj **Heat transfer** po **Electro-statics**; zobacz samouczek **Multifizyka**.

### 4.3 Pole magnetyczne

Wybierz **Magnetic field - Wektor [3]**. Jest ono przechowywane w węzłach, więc każdy węzeł ma wartość, a rysunek jest gładki. Zaznacz **Mapa kolorów** i **Pokaż legendę**. Zakres kolorów wynosi od około `3,6e-8` `[T]` do `0,0205` `[T]`.

![Pole magnetyczne](image-EM-Magnetic_field.png)

Czego się spodziewać:

- Pole **krąży wokół pręta**, prostopadle do prądu, zgodnie z regułą prawej dłoni.
- Jest **zerowe na osi** (kolor niebieski na środku ścian końcowych) i rośnie w kierunku powierzchni, gdzie jest największe, wzdłuż środka długich ścian.
- Jest **słabsze przy końcach** pręta niż w środku. Model zawiera tylko sam pręt, więc prąd pojawia się na jednym końcu i znika na drugim, a przewodów zasilających, które zamknęłyby obwód, brakuje. Wynikiem jest wyłącznie pole modelowanego przewodnika.
- Największa wartość, `20,5` `[mT]`, jest o około 15 % niższa od `24` `[mT]` oszacowanych dla okrągłego przewodnika w kroku 2.4, ponieważ w przekroju kwadratowym duża część prądu płynie dalej od powierzchni niż w okrągłym.

### 4.4 Pole wektorowe

Pole wektorowe rysuje zmienną wektorową w postaci strzałek, co pokazuje krążenie pola magnetycznego.

**Menu:** _Geometria -> Pole wektorowe -> Utwórz pole wektorowe_

W oknie **Edytor pól wektorowych** wybierz **Volume 1** na liście **Model** i **Magnetic field** na liście **Zmienne** (zawiera ona zmienne wektorowe encji: **Electric field**, **Current density** i **Magnetic field**), pozostaw zaznaczone **Pole wektorowe 3D** i kliknij **OK**.

![Utwórz pole wektorowe](image-EM-Create_vector_field.png)

Pole wektorowe zostaje dodane do **drzewa modelu** w grupie **Pola wektorowe**. Usuń zaznaczenie **Objętości**, zaznacz **Pola wektorowe** i wybierz **Magnetic field**. Zaznacz **Mapa kolorów** i **Groty strzałek** (w części **Właściwości wyświetlania** pod drzewem), a jeśli strzałki są za duże, zmniejsz wartość **Skala odkształcenia i strzałek**.

![Pole wektorowe pola magnetycznego](image-EM-Magnetic_vector_field.png)

Wykonaj te same kroki dla **Current density**, aby zobaczyć kierunek prądu, od końca **Supply** do końca **Ground**.

## 5. Utworzenie raportu

Najpierw ustaw obszar 3D w stanie, który chcesz opublikować, ponieważ raport zawiera jego obraz: zaznacz tylko **Objętości** (usuń zaznaczenie **Pola wektorowe**), wybierz **Volume 1** i wyświetl zmienną, którą chcesz zaprezentować, tutaj **Magnetic field** z **Mapa kolorów** i **Pokaż legendę**.

**Menu:** _Raport -> Utwórz raport_

Program może tworzyć raporty w wielu formatach (HTML, Markdown, ODT i PDF); wszystkie są domyślnie zaznaczone. Tym razem wystarczy utworzyć tylko dokument **PDF**, więc odznacz wszystkie formaty oprócz **Portable Document Format(PDF)** i kliknij **OK**.

![Utwórz raport](image-EM-Create_report.png)

Po utworzeniu raportu zostanie wyświetlony komunikat **Documents have been generated.** (Dokumenty zostały utworzone). Zamknij go, klikając **OK**.

![Raport utworzony](image-EM-Create_report-done.png)

Utworzone dokumenty nie są wyświetlane automatycznie. Aby je zobaczyć, otwórz zakładkę **Dokumenty** po lewej stronie okna głównego, gdzie są wymienione pod nazwą modelu (**Bar**): raport (**Bar.pdf**) w grupie **Dokumenty**, a obraz obszaru 3D użyty w raporcie (**Bar-00000001.png**) w grupie **Obrazy**. Kliknij dwukrotnie dokument, który chcesz wyświetlić.

![Drzewo dokumentów](image-EM-Document_tree.png)

Menu **Raport** oferuje bardziej szczegółowe widoki, których można używać obok raportu: **Statystyki modelu**, **Plik dziennika solvera**, **Zbieżność solvera** i **Punkty monitorowania**.

## 6. Rozwiązywanie problemów

| Objaw | Przyczyna |
|---|---|
| **Encja ... nie ma przypisanego materiału.** przy uruchamianiu solvera | materiał musi być przypisany każdej encji, zarówno powierzchniom, jak i objętości |
| Rozwiązanie elektrostatyki nie jest zbieżne | nigdzie nie przypisano warunku **Electric potential** |
| Cały pręt ma jeden potencjał | przypisano tylko jeden potencjał albo oba mają tę samą wartość |
| **Encja ma przypisany materiał, któremu brakuje wymaganych właściwości.** | materiałowi brakuje przenikalności względnej, przewodności elektrycznej lub gęstości |
| Potencjał jest zerowy wszędzie poza ścianami z zadaną wartością | encja ma zerową przenikalność względną, więc nie ma sztywności |
| Rezystywność elektryczna jest wszędzie zerowa | przewodność elektryczna wynosi zero, więc prąd nie płynie |
| Pole magnetyczne jest wszędzie zerowe | brak gęstości prądu: potencjały są równe albo materiał nie ma przewodności elektrycznej |
| **Electro-statics** nie można odznaczyć osobno | oczekiwane, **Magneto-statics** go wymaga |
| Pole magnetyczne jest słabsze na końcach pręta | oczekiwane, droga prądu jest otwarta, zobacz 4.3 |

## 7. Co dalej

- Podręczniki teorii **Elektrostatyka** i **Magnetostatyka** opisują równania, wszystkie dane wejściowe i ograniczenia obu solverów oraz pokazują, jak sprawdza się pole magnetyczne z dala od przewodnika.
- Samouczek **Multifizyka** łączy **Electro-statics** z **Heat transfer** i **Stress analysis**, aby pokazać cieplny efekt prądu.
- Wartości w punkcie można odczytać za pomocą **punktów monitorowania**, definiowanych przez **Menu:** _Problem -> Zdefiniuj punkty monitorowania_ i wyświetlanych przez **Menu:** _Raport -> Punkty monitorowania_.
- Pole magnetyczne można pokazać w przestrzeni wokół przewodnika, tworząc siatkę obszaru powietrza jako osobnej encji objętościowej z materiałem bez przewodności elektrycznej; zobacz punkt **Wyniki i rekordy** w podręczniku **Magnetostatyka**.
