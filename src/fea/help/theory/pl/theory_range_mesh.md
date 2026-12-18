# Generator siatki Range - Podręcznik teorii i przewodnik użytkownika

Ten dokument opisuje generator siatek czworościennych Range FEA,
`range-element-lib`: geometrię, którą przyjmuje, algorytmy wypełniające tę
geometrię elementami, znaczenie jego ustawień jakości, graficzny interfejs
użytkownika oraz opracowany przykład siatkowania.

Generator **Range** jest używany przez **Generuj siatkę 3D** do tworzenia
czworościennych siatek objętościowych.

Generator przygotowuje dyskretyzację, na której rozwiązywany jest problem
fizyczny. Nie rozwiązuje równania pola, nie przypisuje materiałów i nie dowodzi,
że rozwiązanie jest niezależne od siatki. Te części analizy wyjaśniają
odpowiednie podręczniki problemów, takie jak [Przepływ płynów](theory_fluid.md)
i [Wymiana ciepła](theory_heat.md).

**Spis treści**

1. [Podstawy teoretyczne](#1-podstawy-teoretyczne)
2. [Interfejs graficzny](#2-interfejs-graficzny)
3. [Samouczek - siatka sześcianu
   jednostkowego](#3-samouczek---siatka-sześcianu-jednostkowego)
4. [Sprawdzanie siatki](#4-sprawdzanie-siatki)
5. [Ograniczenia i rozwiązywanie
   problemów](#5-ograniczenia-i-rozwiązywanie-problemów)
6. [Interfejs biblioteki](#6-interfejs-biblioteki)

---

## 1. Podstawy teoretyczne

### 1.1 Obszar, geometria wejściowa i więzy

Niech `Omega` będzie trójwymiarowym obszarem, który ma zostać pokryty siatką.
Jego brzeg jest dany płaskimi trójkątami. Dodatkowe trójkąty mogą oddzielać
materiały lub podobszary wewnątrz `Omega`, a zadane krawędzie mogą reprezentować
linie lub cechy geometryczne, które muszą przetrwać siatkowanie.

Taki opis to **kompleks odcinkowo liniowy**: geometria składa się z punktów,
odcinków prostych i płaskich fragmentów. Zakrzywiona powierzchnia CAD jest
reprezentowana przez swoje trójkąty powierzchniowe; generator nie ma dostępu do
pierwotnej powierzchni CAD, na którą mógłby rzutować nowy węzeł.

| Dane wejściowe | Znaczenie |
|---|---|
| Węzły | Współrzędne, opcjonalny znacznik punktu i opcjonalna dodatnia wartość rozmiaru siatki |
| Trójkąty | Brzeg zewnętrzny i wewnętrzne powierzchnie rozdziału, ze znacznikami powierzchni |
| Krawędzie | Zadane odcinki, ze znacznikami linii |
| Istniejące czworościany | Opcjonalne objętości źródłowe i powierzchnie rozdziału do odbudowy |

Znaczniki są identyfikatorami całkowitymi. Pozwalają aplikacji powiązać
wygenerowane encje z grupami punktów, linii, powierzchni i objętości. Sama
biblioteka nie interpretuje znacznika jako materiału, warunku brzegowego ani
jednostki fizycznej.

Powierzchnia musi być **zamknięta i zgodna**. Trójkąty mogą się stykać we
wspólnym wierzchołku lub wzdłuż całej wspólnej krawędzi. Przecięcie, szczelina
albo wierzchołek leżący wewnątrz krawędzi innego trójkąta bez odpowiedniego
podziału nie tworzą zgodnego brzegu. Jawne więzy liniowe na powierzchni również
wymagają zgodnej topologii powierzchni. Zaleca się spójną orientację
powierzchni.

Należy odróżnić wymagania biblioteki wobec danych wejściowych od przebiegu pracy
w aplikacji. **Sprawdź integralność powierzchni** w aplikacji może próbować
podzielić przecinające się elementy przed wywołaniem generatora. To
przetwarzanie wstępne należy do `range-model-lib`; sam `RTetraMesher` go nie
wykonuje.

### 1.2 Czworościany i miary geometryczne

Czworościan liniowy ma cztery położenia wierzchołków `a`, `b`, `c` i `d`.
Zdefiniujmy

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Generator porządkuje wierzchołki wyjściowe tak, aby `D > 0`. Wyznacznik równy
zeru oznacza płaski czworościan; wyznacznik ujemny oznacza odwróconą kolejność
wierzchołków. Diagnostyka numeryczna odrzuca także objętości nieskończone lub
nieokreślone.

Sześć długości krawędzi to `l_ij = |x_j - x_i|`. Nie wolno mylić dwóch miar
kształtu używanych przez generator:

| Miara | Definicja | Czworościan foremny |
|---|---|---|
| Stosunek promień/krawędź `q_R` | Promień kuli opisanej `R` podzielony przez najkrótszą krawędź `l_min` | `sqrt(6)/4`, w przybliżeniu `0.6123724` |
| Współczynnik kształtu `q_A` | Najdłuższa krawędź `l_max` podzielona przez najmniejszą wysokość `h_min` | `sqrt(3/2)`, w przybliżeniu `1.224745` |
| Minimalny kąt dwuścienny | Najmniejszy kąt wewnętrzny między dwiema ścianami czworościanu | w przybliżeniu `70.52878 degrees` |

**Stosunek promień/krawędź** steruje zagęszczaniem. **Współczynnik kształtu**
jest podawaną statystyką. Limit promień/krawędź równy `1.6` nie oznacza więc
limitu współczynnika kształtu równego `1.6`.

Jeśli `A_i` jest polem ściany przeciwległej do wierzchołka `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Środek kuli opisanej `o = a + r` wyznacza się z

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Dla spójnie zorientowanych normalnych ścian `n_i` i `n_j` wewnętrzny kąt
dwuścienny można obliczyć jako

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

z przeliczeniem na stopnie. Ta postać zachowuje małe kąty pewniej niż
odejmowanie niemal równych wartości przy obliczaniu arcus cosinusa.

**Element zdegenerowany** (sliver) może mieć krawędzie porównywalnej długości, a
mimo to niemal zerową objętość. Same długości krawędzi lub stosunek
promień/krawędź nie wystarczają zatem do kontroli jakości: sprawdź także kąty
dwuścienne i liczbę elementów prawie płaskich.

### 1.3 Początkowa tetraedryzacja Delaunaya

`RDelaunayTetrahedralizer` wychodzi od punktów wejściowych. Wybiera
niezdegenerowany czworościan początkowy i wstawia pozostałe punkty przyrostową
konstrukcją **Bowyera-Watsona**:

1. Zlokalizowanie nowego punktu w bieżącej tetraedryzacji.
2. Znalezienie spójnej wnęki czworościanów, których kule opisane go zawierają.
3. Usunięcie tych czworościanów.
4. Połączenie nowego punktu z trójkątnym brzegiem wnęki.
5. Aktualizacja informacji o sąsiadach i położeniu wierzchołków.

Tetraedryzacja Delaunaya spełnia warunek pustej kuli: otwarta kula opisana na
czworościanie nie zawiera żadnego innego punktu wejściowego. Jest to użyteczny
układ początkowy, ale nie odtwarza każdego zadanego trójkąta powierzchni ani nie
gwarantuje dobrego minimalnego kąta dwuściennego.

Przed wstawianiem punkty są porządkowane wzdłuż krzywej wypełniającej
przestrzeń, aby kolejne położenia leżały zwykle blisko siebie. Zduplikowane
współrzędne wykryte podczas wstawiania są przypisywane do istniejącego aktywnego
wierzchołka. Nie jest to ogólne scalanie bliskich węzłów ani naprawa
powierzchni. Bezpośrednie dane wyjściowe mogą zawierać nieużywane zduplikowane
wpisy wejściowe, ponieważ pozycje węzłów wejściowych na liście węzłów są
zachowywane.

Zewnętrze otoczki wypukłej reprezentują **czworościany widmowe** z wierzchołkiem
w nieskończoności. Zapewniają jawne zewnętrze do lokalizacji punktów i
późniejszej klasyfikacji obszarów; nigdy nie są eksportowane jako elementy
skończone.

### 1.4 Odporne predykaty i tolerancja geometryczna

Decyzjami topologicznymi sterują dwa predykaty:

| Predykat | Decyzja |
|---|---|
| `orient3d(a,b,c,d)` | Po której stronie płaszczyzny przechodzącej przez trzy punkty leży czwarty punkt |
| `inSphere(a,b,c,d,p)` | Czy `p` leży wewnątrz, na zewnątrz czy na kuli opisanej na dodatnio zorientowanym czworościanie |

`RGeometricPredicates` najpierw oblicza wyrażenie zmiennoprzecinkowe wraz z
oszacowaniem błędu. Niepewny znak jest obliczany ponownie za pomocą rozwinięć
zmiennoprzecinkowych. Konfiguracje dokładnie współsferyczne rozstrzyga
deterministyczne zaburzenie symboliczne oparte na kolejności punktów, a nie
fizyczne przesuwanie węzłów.

Predykaty te chronią decyzje o znaku. Współrzędne, środki kul opisanych,
położenia po wygładzaniu i większość wartości jakości pozostają wielkościami
zmiennoprzecinkowymi. Dokładne predykaty nie czynią dokładną całej
skonstruowanej geometrii ani nie sprawiają, że każde dane wejściowe z więzami
dadzą się odtworzyć.

Bezwymiarowa **tolerancja współpłaszczyznowości** ma inną rolę. Sąsiednie
trójkąty powierzchni z tym samym znacznikiem mogą należeć do jednej fasety, gdy
ich normalne spełniają test kątowy

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

a trójkąty leżą po przeciwnych stronach wspólnej krawędzi. Siatka używa również
skalowanych tolerancji orientacji, aby uniknąć tworzenia numerycznie płaskich
komórek w pobliżu płaszczyzny. Opcja ta nie jest bezwzględną odległością do
scalania dowolnych bliskich powierzchni ani do zamykania otworów.

### 1.5 Odtwarzanie brzegu i płaskie fasety

W początkowej siatce Delaunaya może brakować zadanych krawędzi lub trójkątów.
Odtwarzanie brzegu czyni je częścią siatki czworościennej.

Brzeg roboczy zawiera **pododcinki** i **podściany**. Pododcinek to krawędź,
której nie wolno usunąć przez odwrócenie: jawna linia, granica grupy
powierzchni, ostra krawędź lub inna krawędź rozdzielająca fasety. Podściana to
trójkąt bieżącej triangulacji brzegu.

Sąsiednie współpłaszczyznowe trójkąty z tym samym znacznikiem, nierozdzielone
pododcinkiem, tworzą **fasetę**. Obrys fasety jest zadany; jej wewnętrzne
przekątne mogą się zmieniać. Płaska powierzchnia może więc po wygenerowaniu mieć
inny układ trójkątów, mimo że jej kształt i grupa powierzchni są zachowane.

Brakujące pododcinki są obsługiwane przed brakującymi podścianami. Odtwarzanie
może:

- przejąć zgodną przekątną lub sprawdzoną triangulację płaskiego fragmentu
  obecną już w siatce objętościowej;
- podzielić odcinek z więzami;
- wstawić węzeł na fasecie i zastąpić jej lokalną triangulację powierzchni;
- ponowić w środku ciężkości trójkąta nieudane umieszczenie w środku kuli
  opisanej.

Zastąpienie płaskiego fragmentu jest sprawdzane przed zatwierdzeniem, łącznie z
jego brzegiem, krawędziami z więzami, zbiorem wierzchołków, polem, orientacją i
znacznikiem powierzchni. Pozwala to uniknąć wymuszania jednego wyboru płaskich
przekątnych przez wielokrotny podział.

Wstawiony punkt zastępuje wnękę objętościową, której brzeg jest z tego punktu
widoczny. Odtworzone podściany brzegu blokują wnęki, chyba że same są jawnie
zastępowane. Dzięki temu zagęszczanie nie przekracza już odtworzonej ściany ani
powierzchni rozdziału materiałów.

Odtwarzanie ma zabezpieczenia długości i nakładu pracy. Obecna minimalna skala
podziału opiera się na przekątnej prostopadłościanu otaczającego model
`L_model`:

```
l_split = 1e-8 * L_model
```

Cecha z więzami może osiągnąć tę granicę przez wielokrotne podziały nawet wtedy,
gdy pierwotna powierzchnia ma znacznie większe trójkąty. Niepowodzenie w tej
skali jest niepowodzeniem odtwarzania, a nie dowodem, że trójkąty wejściowe się
przecinają.

### 1.6 Usuwanie zewnętrza i klasyfikacja obszarów

Po odtworzeniu trójkąty działają jak bariery w grafie sąsiedztwa czworościanów.
Klasyfikacja najpierw rozchodzi się od czworościanów widmowych bez przekraczania
tych barier. Wszystkie osiągnięte w ten sposób komórki skończone leżą poza
obszarem i są wykluczane z eksportowanej siatki.

Każdy pozostały spójny zbiór czworościanów staje się **obszarem**. Pozwala to na
oddzielne bryły i zgodne wewnętrzne powierzchnie rozdziału materiałów.

Zamknięta powłoka wewnętrzna nie jest automatycznie pustą wnęką. Oddziela
kolejny ograniczony obszar, który również jest pokrywany siatką. Otwór
przelotowy połączony z zewnętrzem to inny przypadek: jego pusta przestrzeń jest
osiągalna z zewnątrz. `RTetraMeshData` nie ma jawnych danych wejściowych z
punktami otworów, które pozwalałyby usunąć dowolny zamknięty obszar. Przy
modelowaniu zagnieżdżonych powłok sprawdź, które obszary pozostały.

### 1.7 Zagęszczanie: rozmiar, kształt i naruszanie

Po włączeniu **Siatka wysokiej jakości** `RTetraMeshRefiner` umieszcza
nieakceptowalne komórki w kolejce priorytetowej. Naruszenia rozmiaru są
obsługiwane przed naruszeniami kształtu.

Czworościan może zostać oznaczony do zagęszczenia, gdy nie spełnia
któregokolwiek aktywnego kryterium:

```
V > V_max                          kryterium maksymalnej objętości
R / l_min > q_max                  kryterium promień/krawędź
theta_min,free < theta_requested    kryterium kąta dwuściennego
R > 0.75 * h                       kryterium funkcji rozmiaru siatki
```

`h` jest średnią dodatnich wartości rozmiaru siatki w węzłach wierzchołkowych
komórki. Rozmiary dla nowych węzłów są interpolowane z istniejących informacji o
siatce. Gdy aktywne są zarówno maksymalna objętość, jak i funkcja rozmiaru,
każda z nich może oznaczyć komórkę jako zbyt dużą.

Funkcja rozmiaru to pożądana skala lokalna, a nie obietnica, że każda krawędź
znajdzie się między minimalną i maksymalną długością krawędzi podaną w
interfejsie. Właściwy test komórki używa promienia kuli opisanej. Dla
porównania, czworościan foremny o długości krawędzi `a` ma

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Zagęszczanie proponuje środek kuli opisanej. Gdyby dotarcie do niego lub jego
wstawienie naruszyło krawędź lub ścianę z więzami, rozważany jest zamiast tego
podział tej cechy brzegu. Wstawienia podlegają także kontroli minimalnego
odstępu i ochrony cech. Po przyjętych wstawieniach następuje lokalna naprawa, a
nowo powstałe złe komórki wracają do kolejki.

Para zadanych ścian ustala kąt dwuścienny między nimi. Przy sprawdzaniu żądanego
minimalnego kąta dwuściennego generator oddziela takie kąty **wymuszone
geometrią** od kątów swobodnych. Podział nie może usunąć kąta narzuconego przez
powierzchnię wejściową bez zmiany tej powierzchni.

Zagęszczanie jest ograniczone liczbą przebiegów, limitami ponowień, minimalnymi
długościami, zabezpieczeniami odstępu i budżetami węzłów. Może zwrócić poprawną
siatkę, która nadal nie spełnia celów jakości lub rozmiaru. O tym, czy cele
osiągnięto, mówią ostrzeżenie i końcowe liczby, a nie samo pomyślne zakończenie.

### 1.8 Ograniczona optymalizacja lokalna

`RTetraMeshOptimizer` wykonuje początkową naprawę po klasyfikacji. Przy
włączonym siatkowaniu jakościowym wykonuje również końcową optymalizację po
zagęszczeniu. Naprawy są operacjami lokalnymi, obejmującymi odwracanie ścian i
krawędzi, przemieszczanie kwalifikujących się dodanych wierzchołków wewnętrznych
oraz ograniczone próby wymiany fragmentu siatki lub umieszczenia punktu dla
trudnych komórek.

Optymalizator sprawdza w proponowanych zamianach dodatnią objętość, topologię,
spójność obszarów, zadane ściany i krawędzie oraz akceptowalność jakości.
Wierzchołki brzegowe nie są wygładzane poza swoją powierzchnię. Pierwotne
wierzchołki wejściowe nie kwalifikują się do operacji przemieszczania dodanych
wierzchołków wewnętrznych.

Ocena jakości obejmuje średni stosunek

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 po sześciu krawędziach )
```

który wynosi `1` dla czworościanu foremnego i dąży do `0`, gdy komórka się
spłaszcza. Jest rozpatrywany razem z miarami promień/krawędź i kątów
dwuściennych, z regułami akceptacji właściwymi dla etapu.

Nie deklaruje się globalnego optimum ani zakończenia przy idealnej jakości.
Uporządkowane przebiegi, odwiedziny fragmentów siatki i próby umieszczenia mają
skończone budżety. Komunikat o osiągniętym budżecie kolejki opisuje limit pracy;
nie oznacza nieprawidłowego elementu ani nieudanego odtwarzania brzegu.

### 1.9 Wynik liniowy i kwadratowy

Siatka geometryczna jest generowana z czworościanów czterowęzłowych. Dla wyniku
**Kwadratowe (drugiego rzędu)** w środku każdej unikatowej krawędzi dodawany
jest następnie jeden węzeł, wspólny dla elementów przylegających do tej
krawędzi:

| Encja | Liniowa | Kwadratowa |
|---|---|---|
| Krawędź | 2 węzły wierzchołkowe | 2 węzły wierzchołkowe i 1 węzeł w środku krawędzi |
| Trójkąt | 3 węzły wierzchołkowe | 3 węzły wierzchołkowe i 3 węzły w środkach krawędzi |
| Czworościan | 4 węzły wierzchołkowe | 4 węzły wierzchołkowe i 6 węzłów w środkach krawędzi |

Dla współrzędnych barycentrycznych czworościanu od `L_0` do `L_3` standardowe
kwadratowe funkcje kształtu związane z tymi węzłami to

```
N_i  = L_i * (2 * L_i - 1)     wierzchołek i
N_ij = 4 * L_i * L_j           krawędź i-j
```

Węzły środkowe pozostają na prostych krawędziach. Wybór drugiego rzędu nie
rzutuje fasetowego brzegu na zakrzywioną powierzchnię CAD, nie poprawia kształtu
podstawowych komórek liniowych ani nie wykonuje kolejnego przebiegu
zagęszczania. Statystyki jakości używają geometrii węzłów wierzchołkowych;
dodane węzły środkowe są liczone osobno.

Wynik kwadratowy nie oznacza też, że każdy solver fizyczny obsługuje te typy
elementów. Przed wyborem rzędu dla analizy sprawdź odpowiedni podręcznik
problemu.

### 1.10 Odbudowa i przenoszenie wyników

**Odbuduj siatkę (użyj ponownie bieżących węzłów)** dostarcza istniejące
czworościany jako dodatkową informację o obszarach i ich powierzchniach
rozdziału. Ściany oddzielające różne znaczniki objętości źródłowych są
odtwarzane, nawet jeśli model nie ma tam jawnych trójkątów powierzchni.

Odbudowa i tak zaczyna się od nowej tetraedryzacji wejściowych węzłów
wierzchołkowych. Nie zachowuje każdego starego elementu, każdej starej ściany
ani starych numerów elementów. Obszary wyjściowe są wiązane ze znacznikami
objętości źródłowych przez próbkowanie czworościanów źródłowych. Po złożonej
przebudowie siatki sprawdź przypisania obszarów i materiałów.

Na poziomie aplikacji dane wejściowe drugiego rzędu są przed generowaniem
redukowane do geometrii węzłów wierzchołkowych. Jeśli zażądano wyniku drugiego
rzędu, tworzone są nowe węzły środkowe. Przy bezpośrednim wywołaniu biblioteki
odpowiednią konwersję danych wejściowych musi zapewnić wywołujący.

Opcję **Zachowaj obliczone wyniki** obsługuje `RMeshResultsInterpolator` w
`range-model-lib`. Zmienne węzłowe są przenoszone przez interpolację na
elementach; zmienne elementowe przejmują wartości ze zlokalizowanych elementów
źródłowych odpowiedniego rodzaju. Gdy nowe położenie leży poza starą siatką,
można użyć informacji o najbliższym elemencie.

Takie przeniesienie nie jest nowym rozwiązaniem ani zachowawczym rzutowaniem
masy, energii lub sił. Przed przyjęciem wyników na nowej siatce sprawdź bilanse
i rozwiąż problem ponownie.

---

## 2. Interfejs graficzny

Otwórz `Geometria` -> `Objętość` -> `Generuj siatkę czworościenną`, aby
wyświetlić **Generuj siatkę 3D**. Krótszy opis akcji znajduje się w dokumencie
[Generuj siatkę
czworościenną](../../actions/pl/action_geometry-volume_generate_tetrahedra.md).

Do wygenerowania geometrii nie jest potrzebny materiał ani typ problemu. Są
potrzebne później, do analizy, która jej używa.

### 2.1 Rząd i kontrole geometrii

| Ustawienie | Znaczenie dla generatora Range |
|---|---|
| Rząd elementów | Wynik liniowy lub kwadratowy; wstępnie wybrany jest rząd istniejącej siatki objętościowej |
| Sprawdź integralność powierzchni | Próba podziału przecięć przed generowaniem; domyślnie włączona dla modelu bez objętości |
| Odbuduj siatkę (użyj ponownie bieżących węzłów) | Użycie istniejących obszarów czworościennych i powierzchni rozdziału; dostępne, gdy objętości już istnieją |
| Zachowaj obliczone wyniki | Interpolacja istniejących zmiennych na nową siatkę; dostępne, gdy istnieją zmienne |

Aplikacja siatkuje kopię roboczą. Wygenerowany model wraca do sesji po pomyślnym
wygenerowaniu i konsolidacji. Wersję modelu sprzed generowania zapisuje zadanie
siatkowania aplikacji.

Przetwarzanie integralności powierzchni nie zastępuje kontroli geometrii.
Powierzchnia bez przecięć nadal może mieć szczelinę, wiszący węzeł, niezgodne
powierzchnie rozdziału lub cechy, których odtwarzanie nie potrafi rozwiązać.

### 2.2 Ustawienia jakości

| Ustawienie | Znaczenie |
|---|---|
| Siatka wysokiej jakości | Włącza zagęszczanie według rozmiaru/jakości i końcową optymalizację; odtwarzanie brzegu i początkowa naprawa odbywają się także po wyłączeniu |
| Maksymalna objętość elementu | Dodatnia żądana górna granica objętości; `0` wyłącza to pojedyncze kryterium |
| Generuj funkcję rozmiaru siatki | Buduje przestrzennie zmienną pożądaną skalę z istniejącej zmiennej wynikowej |
| Zmienna źródłowa | Wynik, którego gradient przestrzenny steruje polem rozmiaru, także przy zmianach kierunku wyników wektorowych |
| Minimalna długość krawędzi | Dolna pożądana wartość pola rozmiaru, przypisywana miejscom o dużej zmienności |
| Maksymalna długość krawędzi | Górna pożądana wartość pola rozmiaru, przypisywana miejscom o małej zmienności |

Ustawienia pola rozmiaru wymagają istniejącej zmiennej i są używane tylko wtedy,
gdy włączone są zarówno **Siatka wysokiej jakości**, jak i **Generuj funkcję
rozmiaru siatki**. Funkcja rozmiaru nie powstaje przez samo ponowne otwarcie
okna: jest to opcja jawna. Wybierz dodatnie długości, przy czym minimum nie może
być większe niż maksimum. Pole rozmiaru odpowiada **zmianie na jednostkę
odległości**, a nie wartości ani modułowi wybranego wyniku. Dla każdego elementu
wskaźnikiem jest największa zmiana kierunkowa między parami węzłów

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

gdzie dla wyników wektorowych licznik jest normą euklidesową różnic składowych.
Pole prędkości zmieniające kierunek może więc zażądać zagęszczenia nawet przy
stałej wartości prędkości. Wyniki elementowe są najpierw interpolowane do
węzłów. Każdy węzeł otrzymuje największy wskaźnik spośród przylegających
elementów.

Gradienty zerowe i nieprzekraczające `0.001` najsilniejszego gradientu używają
**Maksymalna długość krawędzi**. Różnice rzędu zaokrągleń zmiennoprzecinkowych
są pomijane. Silniejsze gradienty zmniejszają żądany rozmiar w kierunku
**Minimalna długość krawędzi**; okno osiąga nasycenie przy połowie
najsilniejszego gradientu. Porównanie jest względne w obrębie wybranego pola, a
nie jest bezwzględnym progiem w jednostkach temperatury, ciśnienia czy innej
zmiennej. Równomierny niezerowy gradient żąda równomiernego rozmiaru. Stałe pole
żąda wszędzie największego rozmiaru.

Pole rozmiaru nie usuwa istniejących węzłów ani nie wyłącza innych kryteriów
zagęszczania. Aby mały globalny limit objętości nie wymuszał zagęszczania w
płaskich obszarach, ustaw **Maksymalna objętość elementu** na `0` lub wybierz
odpowiednio duży limit, a **Maksymalna długość krawędzi** ustaw na pożądaną
zgrubną skalę. Wymagania jakości elementów i odtwarzanie brzegu nadal mogą
wymagać lokalnego zagęszczenia.

Obecne wartości domyślne aplikacji obejmują limit promień/krawędź `1.6`,
maksymalną objętość `0.1 m^3`, elementy liniowe i włączone siatkowanie
jakościowe. Aplikacja przekazuje generatorowi Range docelowy minimalny kąt
dwuścienny **10 stopni**. Stosunek promień/krawędź, cel kąta dwuściennego,
tolerancja i budżet węzłów biblioteki nie mają w tym oknie osobnych ustawień.
Rozdział 6 odróżnia bezpośrednie wartości domyślne biblioteki od ustawień
aplikacji.

### 2.3 Jednostki i skala modelu

Aplikacja podaje objętość w `m^3`, a długości pola rozmiaru w `m`. Przed
ustawieniem którejkolwiek z wartości upewnij się, że importowane współrzędne
używają zamierzonej skali. Model zaimportowany tysiąc razy za duży ma objętości
miliard razy za duże.

Sama biblioteka nie narzuca układu jednostek. Jeśli jej współrzędne używają
jednostki długości `U`, rozmiary siatki używają `U`, a limity objętości `U^3`.
Kąty są w stopniach, a współczynniki kształtu są bezwymiarowe.

Przy w przybliżeniu równomiernym zagęszczaniu trójwymiarowym zmniejszenie skali
długości o połowę może wymagać mniej więcej ośmiokrotnie większej liczby
komórek. Szczegóły brzegu, naprawy jakości i więzy mogą znacznie zmienić to
oszacowanie.

---

## 3. Samouczek - siatka sześcianu jednostkowego

Ten przykład oddziela kontrole siatki od jakiegokolwiek rozwiązania fizycznego.
Użyj sześcianu wyłącznie powierzchniowego rozciągającego się od `(0,0,0)` do
`(1,1,1)` w metrach, z sześcioma zamkniętymi ścianami. Wersja striangulowana ma
osiem wierzchołków i dwanaście trójkątów. Punkt 6.2 zawiera kompletny przykład
użycia biblioteki dokładnie dla tej geometrii.

Wartości kontrolne z obliczeń analitycznych to

```
Objętość obszaru = 1 m^3
Pole zewnętrzne  = 6 m^2
```

### Krok 1 - sprawdź powierzchnię

Utwórz lub zaimportuj zamknięty sześcian, potwierdź jego wymiary i sprawdź, czy
nie ma otwartych krawędzi, zduplikowanych ścian i niespójnych połączeń.
Powierzchnia, która w widoku tylko wygląda na zamkniętą, może nadal zawierać
różne węzły w pozornie tym samym miejscu.

Zapisz model przed zmianą jego siatki. Zachowaj grupy powierzchni, jeśli
poszczególne ściany mają później otrzymać różne warunki brzegowe.

### Krok 2 - wybierz generator i umiarkowany rozmiar

Otwórz **Generuj siatkę 3D** i ustaw:

| Ustawienie | Wartość |
|---|---|
| Generator siatki | Range |
| Rząd elementów | Liniowe (pierwszego rzędu) |
| Sprawdź integralność powierzchni | Włączone |
| Odbuduj siatkę (użyj ponownie bieżących węzłów) | Wyłączone dla tego modelu wyłącznie powierzchniowego |
| Zachowaj obliczone wyniki | Wyłączone; przykład nie ma zmiennych rozwiązania |
| Siatka wysokiej jakości | Włączone |
| Maksymalna objętość elementu | `0.01 m^3` |
| Generuj funkcję rozmiaru siatki | Wyłączone |

Kliknij **OK**. Generator odtwarza powierzchnię, klasyfikuje zamknięty obszar,
zagęszcza komórki i optymalizuje siatkę.

### Krok 3 - odczytaj wynik przed rozwiązaniem

Potwierdź, że powstała jedna objętość i że nie zgłoszono nieprawidłowych
elementów. Suma objętości czworościanów powinna wynosić `1 m^3`, a pole
zewnętrzne powinno pozostać równe `6 m^2` z dokładnością numeryczną.

Jeśli każdy element spełnia `V <= 0.01 m^3`, do wypełnienia tego sześcianu
potrzeba co najmniej 100 czworościanów. Jest to dolne ograniczenie, a nie
przewidywanie dokładnej liczby komórek: kryteria kształtu mogą wymagać większej
ich liczby, a ostrzeżenie może wskazywać na niespełniony cel rozmiaru.

Sprawdź zakresy jakości, histogramy i liczniki ostrzeżeń. Komunikat o pomyślnym
zakończeniu generowania nie zastępuje sprawdzenia tych wartości.

### Krok 4 - zagęść i porównaj

Powtórz z `Maksymalna objętość elementu = 0.00125 m^3`, zachowując kopię
pierwszej siatki. Dzieli to docelową objętość przez osiem i w przybliżeniu
zmniejsza o połowę skalę długości czworościanu foremnego.

Obie siatki powinny reprezentować ten sam sześcian i zachować jego grupy
powierzchni. Ich liczby węzłów, liczby elementów i wewnętrzne przekątne nie
muszą pozostawać w stałym stosunku. Gdy przypisany jest problem fizyczny,
porównaj na obu siatkach także odpowiedni wynik; sama poprawność geometryczna
nie dowodzi zbieżności rozwiązania.

### Krok 5 - porównaj wynik kwadratowy

Wygeneruj ponownie pierwszą siatkę z wybraną opcją **Kwadratowe (drugiego
rzędu)**. Przy pozostałych ustawieniach bez zmian końcowa konwersja dodaje do
topologii liniowej wspólne węzły środkowe. Nie poprawia miar jakości węzłów
wierzchołkowych. Sprawdź osobną liczbę węzłów środkowych i przed uruchomieniem
upewnij się, że wybrany solver fizyczny przyjmuje elementy kwadratowe.

---

## 4. Sprawdzanie siatki

### 4.1 Geometria, topologia i grupy

Zanim zaufasz wygenerowanej siatce, sprawdź:

- Istnieją oczekiwane obszary; żaden zamknięty obszar nie został omyłkowo uznany
  za pustkę.
- Wewnętrzne powierzchnie rozdziału oddzielają zamierzone grupy objętości.
- Pole powierzchni zewnętrznej i całkowita zamknięta objętość zgadzają się z
  zamierzonym modelem.
- Znaczniki powierzchni, linii i punktów nadal odpowiadają zamierzonym grupom i
  warunkom aplikacji.
- Liczba nieprawidłowych elementów wynosi zero, a każdy wyeksportowany
  czworościan ma dodatnią objętość ze znakiem.

W zamkniętej siatce zewnętrzna ściana trójkątna należy do jednego czworościanu.
Zwykła ściana wewnętrzna należy do dwóch czworościanów. Przy `T` czworościanach
i `F_ext` ścianach zewnętrznych liczba unikatowych ścian trójkątnych spełnia

```
F = (4 * T + F_ext) / 2
```

dla zgodnej rozmaitościowej (manifold) siatki czworościennej. Trójkąty
wewnętrznych powierzchni rozdziału materiałów również są wspólne dla dwóch
czworościanów; nie są to ściany zewnętrzne.

### 4.2 Statystyki i populacje histogramów

Szczegółowe generowanie wypisuje wyrównane tabele w stylu Range z liczbami
wejściowymi i wyjściowymi, minimami/maksimami jakości oraz histogramami.

| Tabela lub pole | Interpretacja |
|---|---|
| Węzły wejściowe i trójkąty powierzchni | Dane przekazane generatorowi, przed dodaniem węzłów |
| Wejściowe krawędzie z więzami | Odcinki jawne i wyprowadzone z geometrii po inicjalizacji brzegu; nie tylko pierwotnie narysowane elementy liniowe |
| Punkty otworów | Zero, ponieważ typ wejściowy nie ma jawnej listy punktów otworów |
| Wygenerowane węzły | Węzły wierzchołkowe, a dla wyniku kwadratowego także dodatkowe węzły środkowe |
| Ściany brzegu zewnętrznego | Ściany przylegające tylko do jednego wyeksportowanego czworościanu |
| Ściany na fasetach wejściowych | Odtworzone trójkąty brzegu i powierzchni rozdziału |
| Dodane węzły na fasetach/odcinkach/we wnętrzu | Gdzie wstawiono węzły Steinera |
| Węzły w środkach krawędzi | Węzły dodane przez końcową konwersję kwadratową, niezależnie od zagęszczania |
| Minimalne kąty wejściowe | Kąty w pierwotnych trójkątach wejściowych i między przylegającymi fasetami wejściowymi, a nie kąty komórek wyjściowych |

Histogram współczynnika kształtu ma **jedną próbkę na prawidłowy czworościan**.
Histogramy kątów ścian mają **dwanaście próbek na prawidłowy czworościan**, po
trzy dla każdej z jego czterech ścian. Histogramy kątów dwuściennych mają
**sześć próbek na prawidłowy czworościan**. Ściana wewnętrzna wnosi wkład przez
obie przylegające komórki; histogram kątów ścian nie jest histogramem
unikatowych trójkątów brzegu.

Przedziały histogramów to:

- Współczynnik kształtu: progi `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, a
  następnie nieograniczony przedział górny. Dokładna wartość progu należy do
  niższego przedziału.
- Kąty ścian: przedziały co dziesięć stopni od `0` do `180 degrees`.
- Kąty dwuścienne: `0-5`, `5-10`, przedziały co dziesięć stopni do `70-80`,
  `80-110`, przedziały co dziesięć stopni do `160-170`, a następnie `170-175` i
  `175-180 degrees`.

Komórki nieprawidłowe są liczone osobno i wykluczane z obliczania zakresów i
histogramów. Mała liczba w histogramie nie może zasłaniać niezerowej liczby
nieprawidłowych elementów.

### 4.3 Ostrzeżenia dotyczące jakości

Końcowe podsumowanie więzów mówi więcej niż pojedynczy kąt minimalny:

| Licznik | Znaczenie |
|---|---|
| Promień/krawędź | Komórki przekraczające aktywny cel promień/krawędź |
| Kąt dwuścienny | Komórki z kątem poniżej celu, który nie leży między dwiema zadanymi ścianami |
| Objętość/rozmiar | Komórki niespełniające aktywnego kryterium objętości albo promienia kuli opisanej i funkcji rozmiaru |
| Prawie płaskie | Komórki z `6*V/l_max^3 < 1e-12` |
| Nieprawidłowe | Komórki z nieprawidłową topologią, niedodatnią lub nieskończoną objętością |
| Kąty wymuszone geometrią | Komórki z kątem poniżej celu między zadanymi ścianami |

Wartość `p95` promień/krawędź to empiryczny 95. percentyl wartości
promień/krawędź komórek. Nie jest to percentyl współczynnika kształtu. Sprawdź
zarówno rozkład, jak i jego najgorsze komórki; dobry percentyl może współistnieć
z kilkoma bardzo złymi elementami.

Raport o kątach poniżej jednego stopnia rozróżnia pary ścian
wewnętrznych/swobodnych i pary ścian zadanych. Komórka może wystąpić w obu
kategoriach, więc tych liczb nie wolno po prostu sumować jak zbiorów
rozłącznych.

**Ostrzeżenie aplikacji o elementach zdegenerowanych** to kolejna, osobna
kontrola oparta na stosunkach odległości węzłów. Może wskazywać zarówno elementy
powierzchniowe, jak i objętościowe. Nie jest tożsama z testem minimalnego kąta
dwuściennego ani elementów prawie płaskich w generatorze.

### 4.4 Postęp, profilowanie i eksport diagnostyczny

Opisy postępu rozróżniają przygotowanie, odtwarzanie brzegu, zagęszczanie,
naprawę, optymalizację, konwersję kwadratową i diagnostykę. Procenty opisują
aktualnie mierzoną listę prac, a nie udział w całkowitym czasie ani oszacowanie
pozostałego czasu. Praca adaptacyjna może rosnąć, gdy podział tworzy więcej
komórek.

Dziennik podaje też czasy etapów i liczniki pracy, takie jak oceny jakości,
trafienia w pamięci podręcznej, przeszukiwania otoczenia wierzchołków,
odwiedziny fragmentów siatki i osiągnięte budżety. Pomagają one ustalić, czy
długie obliczenie zużywa czas na odtwarzanie geometrii, dodawanie węzłów czy
próby lokalnej naprawy jakości.

Przy bezpośrednim wywołaniu biblioteki można ustawić `qualityReportPath`, aby
zażądać raportu diagnostycznego JSON. Zawiera on podsumowanie jakości i do 50
najgorszych komórek, ich sąsiadów, więzy oraz informacje o próbach naprawy.
Opcja ta nie ma osobnego ustawienia w oknie **Generuj siatkę 3D**.

### 4.5 Zbieżność siatkowa wyniku fizycznego

Geometrycznie poprawna siatka jest konieczna, ale nie gwarantuje dokładnego
rozwiązania metodą elementów skończonych. Powtórz analizę na gęstszej siatce i
porównaj wielkość, która ma znaczenie: przemieszczenie, strumień ciepła, spadek
ciśnienia, siłę reakcji lub inną istotną wielkość.

Funkcja rozmiaru sterowana wynikiem używa różnic istniejącej zmiennej, aby
zażądać większej szczegółowości. Nie jest certyfikowanym estymatorem błędu.
Ponowna interpolacja starych wyników na gęstszą siatkę bez ponownego rozwiązania
nie jest badaniem zbieżności.

---

## 5. Ograniczenia i rozwiązywanie problemów

### 5.1 Ograniczenia geometryczne i numeryczne

- **Tylko geometria odcinkowo płaska.** Zagęszczanie powierzchni podąża za
  dostarczoną triangulacją. Krzywizna CAD nie jest odtwarzana z pliku STL ani
  przez wstawianie punktów środkowych.
- **Wymagane są zgodne dane wejściowe.** Biblioteka nie wykonuje dowolnych
  napraw CAD, sum boolowskich, zamykania szczelin ani naprawy przecięć.
  Przetwarzanie wstępne w aplikacji jest osobną, ograniczoną próbą poprawy
  danych wejściowych.
- **Brak jawnych punktów otworów.** Siatką pokrywany jest każdy ograniczony
  obszar pozostały po klasyfikacji zewnętrza. Zagnieżdżone powłoki same w sobie
  nie oznaczają żądania pustej zamkniętej wnęki.
- **Brak powszechnej gwarancji jakości.** Ostre kąty, wąskie cechy i chronione
  więzy mogą uniemożliwić osiągnięcie żądanych celów promień/krawędź, kąta lub
  rozmiaru.
- **Ograniczona praca.** Limity węzłów, przebiegów, odstępu i fragmentów siatki
  zapobiegają nieskończonej naprawie; mogą pozostawić naruszenia jakości lub
  zakończyć odtwarzanie brzegu błędem.
- **Czworościenne siatki objętościowe.** Generator nie tworzy siatek
  sześciościennych, pryzmatycznych warstw przyściennych, ważonych siatek
  Delaunaya ani siatek z kierunkowo anizotropowym polem rozmiaru.
- **Odbudowa zmienia topologię.** Zachowuje geometrię wejściowych węzłów
  wierzchołkowych i używa starych obszarów, ale nie obiecuje zachowania starych
  numerów elementów ani każdej starej przekątnej.
- **Przeniesienie wyników wymaga weryfikacji.** Interpolacja nie jest
  zachowawczym przenoszeniem ani rozwiązaniem równowagi.

### 5.2 Interpretacja typowych wyników

| Wynik | Kontrola lub następny krok |
|---|---|
| Trójkąty nie zamykają żadnej objętości | Sprawdź szczeliny, niepołączone szwy i brakujące ściany; powłoka wizualnie zamknięta może być topologicznie otwarta |
| Nie można podzielić krawędzi lub trójkąta brzegu | Przeczytaj podany powód odrzucenia, identyfikatory węzłów, dokładne współrzędne i minimalną skalę podziału; zbadaj to miejsce przed zmianą tolerancji |
| Nie znaleziono przecięć trójkątów, ale odtwarzanie się nie powiodło | Sprawdź zgodność, skalę cech i numeryczne granice odtwarzania; kontrola przecięć nie jest pełnym testem możliwości siatkowania |
| Zabezpieczenia zagęszczania odrzuciły wstawienia | Sprawdź wąskie cechy i kąty wymuszone; wymuszanie kolejnych wstawień nie jest automatycznie właściwym środkiem |
| Osiągnięto budżet kolejki lub węzłów | Sprawdź, które cele pozostają niespełnione i czy uzasadniona jest dalsza praca albo zmiana geometrii |
| Nieoczekiwany dodatkowy obszar wewnątrz powłoki | Sprawdź różnicę między zamkniętym obszarem materiału a pożądaną pustką |
| Więcej węzłów po zmianie tylko rzędu elementów | Sprawdź liczbę węzłów środkowych; konwersja kwadratowa dodaje węzły interpolacyjne bez kolejnego liniowego zagęszczania |
| Wyniki na nowej siatce zmieniają się po ponownym rozwiązaniu | Porównaj osobno błąd interpolacji, błąd dyskretyzacji i zbieżność rozwiązania fizycznego |

Nie zwiększaj na ślepo tolerancji współpłaszczyznowości tylko po to, aby
nieudany przypadek przeszedł. Zmienia ona klasyfikacje geometryczne i może
zatrzeć rozróżnienia potrzebne modelowi. Podobnie samo zmniejszenie minimalnej
skali podziału może przedłużyć wielokrotny podział bez odtworzenia brakujących
więzów.

---

## 6. Interfejs biblioteki

### 6.1 Klasy, wartości domyślne i zakres opcji

`range-element-lib` zależy od `range-base-lib` i Qt oraz działa na prostych
danych siatki. Nie zależy od `RModel` ani od sesji aplikacji. Konwersja do i z
modelu aplikacji należy do `RModelTetraMesh` w `range-model-lib`.

| Klasa | Odpowiedzialność |
|---|---|
| `RTetraMesher` | Pełny proces generowania |
| `RTetraMeshData` | Węzły, krawędzie, trójkąty, czworościany, znaczniki i sąsiedzi |
| `RTetraMeshOptions` | Ustawienia generowania, zagęszczania i raportowania |
| `RGeometricPredicates` | Odporne znaki orientacji i położenia względem kuli |
| `RDelaunayTetrahedralizer` | Początkowa tetraedryzacja punktów |
| `RTetraMesh` | Lokalizacja punktów, wnęki, topologia i lokalne zamiany |
| `RBoundaryRecovery` | Zadane odcinki/fasety i klasyfikacja obszarów |
| `RTetraMeshRefiner` | Zagęszczanie według rozmiaru/kształtu i zabezpieczenia wstawiania |
| `RTetraMeshOptimizer` | Ograniczona naprawa i poprawa jakości |
| `RTetraMeshQuality` | Ocena jakości i diagnostyka więzów |
| `RTetraMeshStatistics` | Liczby, zakresy i histogramy do szczegółowego raportu |

Są to **bezpośrednie wartości domyślne biblioteki**, a nie kopia wszystkich
ustawień aplikacji:

| Metoda `RTetraMeshOptions` | Wartość domyślna | Znaczenie |
|---|---|---|
| `setVerbose(bool)` | `false` | Szczegółowe statystyki i dane profilowania |
| `setReconstruct(bool)` | `false` | Użycie czworościanów źródłowych dla obszarów/powierzchni rozdziału |
| `setQualityMesh(bool)` | `true` | Zagęszczanie i końcowa optymalizacja |
| `setRadiusEdgeRatio(double)` | `2.0` | Maksymalny żądany `R/l_min`; wartość niedodatnia wyłącza ten test zagęszczania |
| `setMinDihedralAngle(double)` | `0 degrees` | Jawny cel minimalnego kąta przy zagęszczaniu; włączają go wartości dodatnie |
| `setVolumeConstraint(double)` | `0` | Cel maksymalnej objętości; włączają go wartości dodatnie |
| `setUseSizeFunction(bool)` | `false` | Użycie dodatnich rozmiarów podanych w węzłach wejściowych |
| `setTolerance(double)` | `1e-8` | Względna tolerancja współpłaszczyznowości |
| `setMaxSteinerNodes(unsigned int)` | `0` | Użycie wewnętrznego budżetu domyślnego, obecnie 5 000 000 dodanych węzłów |
| `setElementOrder(int)` | `1` | Wynik liniowy; `2` żąda konwersji z węzłami środkowymi |
| `setQualityReportPath(string)` | pusta | Opcjonalny plik diagnostyczny JSON |

Limity węzłów sterują nakładem pracy, a nie dokładną końcową liczbą węzłów.
Podział brzegu może wymagać więcej niż jednego wstawienia, zanim limit
zagęszczania zostanie ponownie sprawdzony; odtwarzanie i optymalizacja mają też
własne zasady ograniczania pracy. Kwadratowe węzły środkowe są dodawane później
i nie należą do budżetu zagęszczania Steinera. Początkowe odtwarzanie brzegu ma
własne zabezpieczenie, obecnie mniejszą z wartości: budżet węzłów i
`100*N_input + 100000` dodanych węzłów.

### 6.2 Przykład - wygeneruj i sprawdź sześcian jednostkowy

Poniższy przykład w C++ używa tych samych ustawień co pierwsza siatka samouczka.
Pliki nagłówkowe i zależności konsolidacji dostarcza cel CMake
`range-element-lib`. Większa aplikacja powinna także obsłużyć `RError`, gdy
generowanie się nie powiedzie.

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

Wyeksportowane czworościany zawierają znaczniki obszarów i indeksy sąsiadów.
Brakujący sąsiad to `RTetraMeshData::noTetrahedron`. Sprawdzaj wygenerowane
znaczniki obszarów, zamiast polegać na określonej kolejności komórek lub
dokładnej liczbie czworościanów.

Dla danych kwadratowych topologia wierzchołków pozostaje w `nodeIDs`; dodatkowe
indeksy są w `midNodeIDs`, a dla krawędzi w `midNodeID`. Kolejność krawędzi
czworościanu to `0-1, 1-2, 2-0, 0-3, 1-3, 2-3`; kolejność krawędzi trójkąta to
`0-1, 1-2, 2-0`. Węzły środkowe następują na wyjściowej liście węzłów po węzłach
wejściowych i węzłach Steinera.

Przy bezpośrednim wywołaniu odbudowującym dane kwadratowe trzeba najpierw
dostarczyć odpowiedni liniowy opis z węzłami wierzchołkowymi. Klasa opakowująca
w aplikacji wykonuje tę konwersję; przekazanie każdego węzła środkowego jako
nowego niezależnego wierzchołka to inne dane wejściowe siatkowania.
