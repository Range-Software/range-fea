# Specyfikacja pliku JSON modelu

## 1. Przegląd

Ten dokument opisuje format JSON modelu. Jeden obiekt JSON zawiera jeden model: jego siatkę, encje z materiałami i warunkami, ustawienia rozwiązywanego problemu oraz obliczone wyniki.

Pliki mają rozszerzenie `.json` i kodowanie UTF-8.

_Uwaga: Aplikacja zapisuje nowe modele w tym formacie. Modele można też zapisywać w plikach `.rbm` (binarny) i `.ram` (tekstowy), które są mniejsze i szybciej się wczytują: w oknie zapisywania należy wybrać "Pliki modelu Range" i podać nazwę pliku z rozszerzeniem `.rbm` lub `.ram`. Model otwarty z takiego pliku jest zapisywany w pierwotnym formacie._

## 2. Struktura najwyższego poziomu

Plik JSON zawiera jeden obiekt Model z następującymi kluczami:

| Klucz | Typ | Opis |
|-----|------|-------------|
| name | Ciąg znaków | Nazwa modelu |
| description | Ciąg znaków | Opis modelu |
| nodes | Tablica | Tablica obiektów Node, zobacz [Siatka](#4-siatka) |
| elements | Tablica | Tablica obiektów Element |
| points | Tablica | Tablica obiektów Point, zobacz [Encje](#5-encje) |
| lines | Tablica | Tablica obiektów Line |
| surfaces | Tablica | Tablica obiektów Surface |
| volumes | Tablica | Tablica obiektów Volume |
| vectorFields | Tablica | Tablica obiektów Vector Field, zobacz [Encje do prezentacji wyników](#7-encje-do-prezentacji-wyników) |
| scalarFields | Tablica | Tablica obiektów Scalar Field |
| streamLines | Tablica | Tablica obiektów Stream Line |
| cuts | Tablica | Tablica obiektów Cut |
| isos | Tablica | Tablica obiektów Iso |
| data | Obiekt | Dane wyświetlania modelu z jednym polem logicznym `selected` |
| problem | Obiekt Problem | Ustawienia problemu, zobacz [Problem](#8-problem) |
| results | Obiekt Results | Obliczone wyniki, zobacz [Wyniki](#9-wyniki) |
| surfaceNeighbors | Tablica | Sąsiedzi elementów powierzchniowych, zobacz [Sąsiedzi elementów](#43-sąsiedzi-elementów) |
| volumeNeighbors | Tablica | Sąsiedzi elementów objętościowych |

Plik nie zawiera wersji formatu.

## 3. Konwencje

**Klucze opcjonalne:** Klucz, który został pominięty lub ma wartość innego typu, zachowuje wartość domyślną. Zawsze muszą być podane tylko `nodes` i `elements`. Pola oznaczone w poniższych tabelach jako wymagane to te, bez których obiektu nie można użyć.

**Indeksy:** Węzły, elementy i encje nie mają własnego identyfikatora. Odwołania do nich używają ich pozycji w tablicy, licząc od 0.

**Wektor:** Tablica dokładnie 3 liczb `[x, y, z]`.

**Liczby, które nie są skończone:** JSON nie może ich przedstawić, są zapisywane jako ciągi znaków "nan", "inf" i "-inf".

**Liczby całkowite:** Liczebności i indeksy muszą być nieujemnymi liczbami całkowitymi. Jeśli choć jedna pozycja tablicy indeksów jest nieprawidłowa, ignorowana jest cała tablica.

**Jednostki:** Wszystkie wartości są w jednostkach SI, współrzędne są w `m`.

**Kody liczbowe:** Niektóre opcje są zapisywane jako liczby, a nie nazwy. Nieznany kod jest ignorowany i używana jest wartość domyślna.

## 4. Siatka

### 4.1 Obiekt Node

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| x | Liczba | Tak | Współrzędna X w `m` |
| y | Liczba | Tak | Współrzędna Y w `m` |
| z | Liczba | Tak | Współrzędna Z w `m` |

### 4.2 Obiekt Element

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| type | Ciąg znaków | Tak | Typ elementu, zobacz tabelę poniżej |
| nodeIDs | Tablica\<Liczba całkowita\> | Tak | Indeksy węzłów elementu, ich liczba musi odpowiadać typowi elementu |

| Typ | Encja | Węzły | Opis |
|------|--------|-------|-------------|
| `elem-point` | Punkt | 1 | Punkt |
| `elem-truss1` | Linia | 2 | Linia liniowa |
| `elem-truss2` | Linia | 3 | Linia kwadratowa: dwa końce i środek |
| `elem-triangle1` | Powierzchnia | 3 | Trójkąt liniowy |
| `elem-triangle2` | Powierzchnia | 6 | Trójkąt kwadratowy: trzy wierzchołki i środki krawędzi 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Powierzchnia | 4 | Czworokąt liniowy |
| `elem-tetrahedron1` | Objętość | 4 | Czworościan liniowy |
| `elem-tetrahedron2` | Objętość | 10 | Czworościan kwadratowy: cztery wierzchołki i środki krawędzi 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Identyfikatory `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` i `elem-hexahedron1` są zarezerwowane dla elementów, które nie są zaimplementowane.

_Uwaga: Identyfikator czworokąta liniowego ma pisownię `elem-1uadrilateral1`. Pisownia ta jest częścią formatu pliku, `elem-quadrilateral1` nie jest rozpoznawany._

### 4.3 Sąsiedzi elementów

`surfaceNeighbors` i `volumeNeighbors` zawierają dla każdego elementu modelu jedną tablicę indeksów elementów, w kolejności `elements`. Elementy innych rodzajów mają pustą tablicę. Dwa elementy są sąsiadami, jeśli mają wspólną krawędź (elementy powierzchniowe) lub ścianę (elementy objętościowe).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Oba klucze można pominąć, sąsiedzi są wtedy obliczani podczas otwierania pliku. To samo dotyczy list, które nie odpowiadają elementom.

## 5. Encje

### 5.1 Wspólne pola

Wszystkie encje, także te do prezentacji wyników, mają następujące pola:

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| name | Ciąg znaków | Nie | Nazwa encji |
| data | Obiekt Display Data | Nie | Właściwości wyświetlania |

### 5.2 Obiekty Point, Line, Surface i Volume

Te encje składają się z elementów. Oprócz wspólnych pól mają:

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| elementIDs | Tablica\<Liczba całkowita\> | Tak | Indeksy elementów tworzących encję |
| material | Obiekt Material | Nie | Materiał, zobacz [Specyfikacja pliku JSON materiału](general_Material_JSON_specification.md) |
| boundaryConditions | Tablica | Nie | Tablica obiektów Boundary Condition |
| initialConditions | Tablica | Nie | Tablica obiektów Initial Condition |
| environmentConditions | Tablica | Nie | Tablica obiektów Environment Condition |

Encja ma co najwyżej jeden warunek każdego typu. Jeśli typ się powtarza, używany jest ostatni.

Jeśli pominięto `environmentConditions`, encja otrzymuje domyślne przyspieszenie grawitacyjne i temperaturę. Pusta tablica oznacza brak warunków otoczenia.

Każdy rodzaj encji z wyjątkiem objętości ma jedną właściwość geometryczną:

| Encja | Pole | Typ | Opis |
|--------|-------|------|-------------|
| Punkt | volume | Liczba | Objętość punktu w `m^3` |
| Linia | crossArea | Liczba | Pole przekroju poprzecznego linii w `m^2` |
| Powierzchnia | thickness | Liczba | Grubość powierzchni w `m` |

### 5.3 Indeks grupy encji

Pola o nazwie `elementGroupIDs` odwołują się do encji za pomocą wspólnego indeksu. Najpierw numerowane są wszystkie punkty, a po nich linie, powierzchnie i objętości. W modelu z 1 punktem, 0 linii i 3 powierzchniami pierwsza powierzchnia ma indeks 1, a pierwsza objętość indeks 4.

### 5.4 Obiekt Display Data

| Pole | Typ | Domyślnie | Opis |
|-------|------|---------|-------------|
| visible | Wartość logiczna | false | Encja jest wyświetlana |
| selected | Wartość logiczna | false | Encja jest zaznaczona |
| color | Tablica\<Liczba całkowita\> | losowy | Czerwony, zielony, niebieski i alfa (0-255), dokładnie 4 liczby |
| drawWire | Wartość logiczna | false | Rysuj jako siatkę krawędziową |
| drawEdges | Wartość logiczna | false | Rysuj krawędzie elementów |
| drawNodes | Wartość logiczna | false | Rysuj węzły elementów |
| drawElementNumbers | Wartość logiczna | false | Rysuj numery elementów |
| drawNodeNumbers | Wartość logiczna | false | Rysuj numery węzłów |
| drawArrowHeads | Wartość logiczna | false | Rysuj groty strzałek |
| drawEqualArrowLength | Wartość logiczna | false | Rysuj strzałki o jednakowej długości |
| drawArrowFrom | Wartość logiczna | true | Strzałki są skierowane od węzła, w przeciwnym razie do węzła |
| drawBoundaryConditions | Wartość logiczna | false | Rysuj symbole warunków brzegowych |
| colorByPatch | Wartość logiczna | false | Kolor według płata elementów |
| colorByViewFactor | Wartość logiczna | false | Kolor według współczynnika widoczności |
| variables | Tablica | pusta | Wyniki wyświetlane na encji, obiekty z polami `type` (Ciąg znaków, zobacz [Zmienne](#11-zmienne)) i `displayType` (Liczba całkowita) |

Wartość `displayType` jest sumą 1 (kolor według wartości) i 2 (deformacja według przemieszczenia), 0 nie wyświetla niczego.

_Uwaga: Encje nie są widoczne, jeśli `visible` nie ma wartości true._

## 6. Warunki

### 6.1 Wspólne pola

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| type | Ciąg znaków | Tak | Typ warunku, zobacz tabele poniżej |
| name | Ciąg znaków | Tak | Nazwa warunku |
| components | Tablica | Tak | Tablica obiektów Component w kolejności podanej w tabelach poniżej |
| problemTypeMask | Liczba całkowita | Tak | Suma kodów typów problemów, których dotyczy warunek, zobacz [Typy problemów](#10-typy-problemów) |
| applyOnPoint | Wartość logiczna | Tylko brzegowe | Warunek można zastosować do punktów |
| applyOnLine | Wartość logiczna | Tylko brzegowe | Warunek można zastosować do linii |
| applyOnSurface | Wartość logiczna | Tylko brzegowe | Warunek można zastosować do powierzchni |
| applyOnVolume | Wartość logiczna | Tylko brzegowe | Warunek można zastosować do objętości |

_Uwaga: Pola te nie są uzupełniane na podstawie typu warunku. Wszystkie muszą być zapisane z wartościami podanymi w tabelach poniżej._

### 6.2 Obiekt Component

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| type | Ciąg znaków | Tak | Zadawana zmienna, zobacz [Zmienne](#11-zmienne) |
| keyType | Ciąg znaków | Nie | Wielkość, od której zależą wartości, `var-time` |
| table | Tablica | Tak | Tablica obiektów z polami `key` (czas w `s`) i `value` (w jednostkach zmiennej), co najmniej jeden |
| enabled | Wartość logiczna | Nie | Składowa jest używana, w razie pominięcia true. Dotyczy warunków z opcjonalnymi składowymi |
| name | Ciąg znaków | Nie | Nazwa składowej, w razie pominięcia pobierana ze zmiennej |
| units | Ciąg znaków | Nie | Jednostki składowej, w razie pominięcia pobierane ze zmiennej. Wartości nie są przeliczane |

Tabela jest obliczana tak samo jak w pliku materiału: pojedynczy wpis to wartość stała, wartości między dwoma czasami są interpolowane liniowo, a poza tabelą używana jest wartość najbliższego wpisu.

### 6.3 Obiekt Boundary Condition

Oprócz wspólnych pól warunek brzegowy ma:

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| explicit | Wartość logiczna | Tak | Warunek zadaje wartość rozwiązywanej zmiennej |
| optional | Wartość logiczna | Tak | Składowe można wyłączać pojedynczo. True tylko dla `bc-displacement` |
| hasLocalDirection | Wartość logiczna | Tak | Warunek działa w kierunku lokalnym. True tylko dla `bc-normal_displacement` i `bc-roller_displacement` |
| explicitLocalDirection | Wartość logiczna | Nie | Użyj `direction` zamiast kierunku wynikającego z geometrii, w razie pominięcia false. Punkty zawsze używają `direction` |
| direction | Wektor | Nie | Kierunek lokalny, w razie pominięcia `[0, 0, 1]` |

Kolumna **Na** podaje encje, do których można zastosować warunek: punkt (P), linia (L), powierzchnia (S) i objętość (V).

| Typ | Nazwa | Na | explicit | problemTypeMask | Składowe |
|------|------|----|----------|-----------------|------------|
| `bc-absorbing_boundary` | Absorbing boundary | P, L, S | false | 2049 | `var-acoustic_absorption_coefficient` |
| `bc-acoustic_impedance` | Acoustic impedance | P, L, S | false | 1 | `var-acoustic_impedance` |
| `bc-charge_density` | Charge density | P, L, S, V | false | 4 | `var-charge_density` |
| `bc-forced_convection` | Forced convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-velocity` |
| `bc-natural_convection` | Natural convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-thermal_expansion_coefficient` |
| `bc-simple_convection` | Simple convection | S | false | 64 | `var-convection_coefficient`, `var-fluid_temperature` |
| `bc-displacement` | Displacement | P, L, S, V | true | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `bc-normal_displacement` | Normal displacement | S | true | 768 | `var-displacement` |
| `bc-roller_displacement` | Roller displacement | P, L, S | true | 768 | `var-displacement` |
| `bc-electric_potential` | Electric potential | P, L, S, V | true | 4 | `var-electric_potential` |
| `bc-force` | Force | P, L, S | false | 768 | `var-force_x`, `var-force_y`, `var-force_z` |
| `bc-force_ua` | Force (unit area) | S | false | 768 | `var-force_unit_area_x`, `var-force_unit_area_y`, `var-force_unit_area_z` |
| `bc-heat` | Heat | P, L, S, V | false | 96 | `var-heat` |
| `bc-heat_rate_ua` | Heat rate (unit area) | S | false | 96 | `var-heat_rate_area` |
| `bc-heat_rate_uv` | Heat rate (unit volume) | V | false | 96 | `var-heat_rate_volume` |
| `bc-velocity_outflow` | Velocity (inflow) | S | true | 1040 | `var-velocity` |
| `bc-volumetric_flow_rate` | Volumetric flow rate (inflow) | S | true | 1040 | `var-volume_flow_rate` |
| `bc-particle_concentration` | Particle concentration | P, L, S | true | 2 | `var-particle_concentration` |
| `bc-particle_flux` | Particle flux (unit area) | S | false | 2 | `var-particle_flux` |
| `bc-particle_mass_transfer` | Particle mass transfer | S | false | 2 | `var-particle_mass_transfer_coefficient`, `var-particle_ambient_concentration` |
| `bc-particle_rate` | Particle rate | P, L, S, V | false | 2 | `var-particle_rate` |
| `bc-pressure` | Pressure | S | false | 768 | `var-pressure` |
| `bc-pressure_explicit` | Pressure (explicit) | S | true | 1040 | `var-pressure` |
| `bc-pressure_implicit` | Pressure (implicit) | S | false | 16 | `var-pressure` |
| `bc-radiation_boundary` | Radiation boundary | S | false | 128 | `var-radiation_emitter`, `var-radiation_receiver`, `var-patch_area`, `var-patch_size`, `var-separation_angle` |
| `bc-temperature` | Temperature | P, L, S, V | true | 96 | `var-temperature` |
| `bc-velocity` | Velocity | P, L, S | false | 1 | `var-velocity` |
| `bc-velocity_potential` | Velocity potential | P, L, S | true | 1 | `var-potential` |
| `bc-volume_fraction` | Volume fraction (inflow) | S | true | 16 | `var-vof` |
| `bc-wall` | Wall | P, L, S | true | 16 | - |
| `bc-wall_frictionless` | Wall (frictionless) | P, L, S | true | 16 | - |
| `bc-wave_displacement` | Wave displacement | P, L, S, V | true | 2048 | `var-wave_displacement` |
| `bc-weight` | Weight | P, L, S | false | 768 | `var-weight` |

### 6.4 Obiekt Initial Condition

Warunek początkowy ma tylko wspólne pola.

| Typ | Nazwa | problemTypeMask | Składowe |
|------|------|-----------------|------------|
| `ic-displacement` | Displacement | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `ic-electric_potential` | Electric potential | 4 | `var-electric_potential` |
| `ic-particle_contamination` | Particle concentration | 2 | `var-particle_concentration` |
| `ic-pressure` | Pressure | 1808 | `var-pressure` |
| `ic-structural_velocity` | Structural velocity | 256 | `var-structural_velocity_x`, `var-structural_velocity_y`, `var-structural_velocity_z` |
| `ic-temperature` | Temperature | 224 | `var-temperature` |
| `ic-velocity` | Velocity | 1040 | `var-velocity_x`, `var-velocity_y`, `var-velocity_z` |
| `ic-velocity_potential` | Velocity potential | 1 | `var-potential` |
| `ic-velocity_potential_velocity` | Velocity potential / s | 1 | `var-potential_velocity` |
| `ic-wave_displacement` | Wave displacement | 2048 | `var-wave_displacement` |

### 6.5 Obiekt Environment Condition

Warunek otoczenia ma tylko wspólne pola.

| Typ | Nazwa | problemTypeMask | Składowe |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Encje do prezentacji wyników

Wszystkie mają [wspólne pola](#51-wspólne-pola) encji. Pole `variableType` to identyfikator z listy [Zmienne](#11-zmienne), pole `elementGroupIDs` podaje encje, na których rysowany jest wynik, zobacz [Indeks grupy encji](#53-indeks-grupy-encji).

| Obiekt | Pole | Typ | Wymagane | Opis |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Ciąg znaków | Tak | Wyświetlana zmienna |
| Vector Field | elementGroupIDs | Tablica\<Liczba całkowita\> | Tak | Encje, na których rysowane jest pole |
| Vector Field | type3d | Wartość logiczna | Nie | Rysuj trójwymiarowe strzałki, w razie pominięcia true |
| Scalar Field | variableType | Ciąg znaków | Tak | Wyświetlana zmienna |
| Scalar Field | elementGroupIDs | Tablica\<Liczba całkowita\> | Tak | Encje, na których rysowane jest pole |
| Scalar Field | type3d | Wartość logiczna | Nie | Rysuj trójwymiarowe symbole, w razie pominięcia true |
| Scalar Field | minPointSize | Liczba | Nie | Najmniejszy rozmiar punktu, w razie pominięcia 0 |
| Scalar Field | maxPointSize | Liczba | Nie | Największy rozmiar punktu, w razie pominięcia 10 |
| Stream Line | variableType | Ciąg znaków | Tak | Zmienna wektorowa, wzdłuż której biegnie linia |
| Stream Line | position | Wektor | Tak | Pozycja początkowa w `m` |
| Stream Line | lineWidth | Liczba całkowita | Nie | Grubość linii w pikselach (1-16), w razie pominięcia 1 |
| Cut | plane | Obiekt | Tak | Płaszczyzna przekroju z polami `position` (Wektor) i `normal` (Wektor) |
| Cut | elementGroupIDs | Tablica\<Liczba całkowita\> | Tak | Przecinane encje |
| Iso | variableType | Ciąg znaków | Tak | Zmienna, z której tworzona jest powierzchnia |
| Iso | variableValue | Liczba | Tak | Wartość zmiennej na powierzchni |
| Iso | elementGroupIDs | Tablica\<Liczba całkowita\> | Tak | Encje, w których tworzona jest powierzchnia |

## 8. Problem

### 8.1 Obiekt Problem

| Pole | Typ | Opis |
|-------|------|-------------|
| taskTree | Obiekt Task | Rozwiązywane typy problemów i ich kolejność |
| timeSolver | Obiekt Time Solver | Rozwiązanie zależne od czasu |
| matrixSolvers | Tablica | Tablica obiektów Matrix Solver |
| monitoringPoints | Obiekt | Obiekt z jednym polem `points`, tablicą obiektów Monitoring Point |
| setup | Obiekt Setup | Ustawienia poszczególnych typów problemów |

### 8.2 Obiekt Task

| Pole | Typ | Domyślnie | Opis |
|-------|------|---------|-------------|
| problemType | Ciąg znaków | "" | Typ problemu, zobacz [Typy problemów](#10-typy-problemów). Pusty ciąg znaków oznacza grupę zadań |
| children | Tablica | pusta | Tablica obiektów Task rozwiązywanych jeden po drugim, używana tylko przez grupę |
| nIterations | Liczba całkowita | 1 | Liczba powtórzeń grupy |
| cvgValue | Liczba | 1e-5 | Wartość zbieżności, która wcześniej kończy powtórzenia, przy 0 wykonywane są wszystkie |

Najwyższe zadanie jest grupą, a typy problemów są jego elementami podrzędnymi:

```json
"taskTree": {
    "problemType": "",
    "nIterations": 1,
    "children": [
        { "problemType": "prb-heat" },
        { "problemType": "prb-stress" }
    ]
}
```

### 8.3 Obiekt Time Solver

| Pole | Typ | Domyślnie | Opis |
|-------|------|---------|-------------|
| enabled | Wartość logiczna | false | Rozwiązuj problem zależny od czasu |
| timeMarchApproximation | Liczba całkowita | 0 | 0 - różnica centralna, 1 - różnica wsteczna, 2 - różnica w przód |
| inputStartTime | Liczba | 0 | Czas początkowy w `s` |
| inputTimeStepSize | Liczba | 0.001 | Wielkość kroku czasowego w `s` |
| inputNTimeSteps | Liczba całkowita | 1 | Liczba kroków czasowych |
| outputFrequency | Liczba całkowita | 1 | Wyniki są zapisywane co n-ty krok czasowy |
| times | Tablica\<Liczba\> | jeden krok | Czasy wszystkich kroków czasowych w `s` |
| currentTimeStep | Liczba całkowita | 0 | Indeks bieżącego kroku czasowego w `times` |
| computedTime | Liczba | 0 | Ostatni obliczony czas w `s` |

### 8.4 Obiekt Matrix Solver

| Pole | Typ | Domyślnie | Opis |
|-------|------|---------|-------------|
| type | Liczba całkowita |  | 1 - metoda gradientów sprzężonych (CG), 2 - uogólniona metoda minimalnych residuów (GMRES) |
| nInnerIterations | Liczba całkowita | 10 (CG), 200 (GMRES) | Liczba iteracji wewnętrznych |
| nOuterIterations | Liczba całkowita | 1000 (CG), 10 (GMRES) | Liczba iteracji zewnętrznych |
| solverCvgValue | Liczba | 1e-10 | Wartość zbieżności |
| outputFrequency | Liczba całkowita | 100 | Zbieżność jest zapisywana co n-tą iterację |

Obiekt bez prawidłowego `type` jest ignorowany. Solver, którego nie podano, zachowuje konfigurację domyślną.

### 8.5 Obiekt Monitoring Point

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| variableType | Ciąg znaków | Tak | Monitorowana zmienna, zobacz [Zmienne](#11-zmienne) |
| position | Wektor | Tak | Pozycja w `m` |

### 8.6 Obiekt Setup

| Obiekt | Pole | Typ | Domyślnie | Opis |
|--------|-------|------|---------|-------------|
|  | restart | Wartość logiczna | false | Kontynuuj od zapisanych wyników |
| radiationSetup | resolution | Liczba całkowita | 200 | Rozdzielczość współczynników widoczności: 100 - niska, 200 - średnia, 300 - wysoka |
| radiationSetup | viewFactorMatrixFile | Ciąg znaków | "" | Plik macierzy współczynników widoczności |
| modalSetup | method | Liczba całkowita | 1 | 0 - postać dominująca, 1 - wiele postaci |
| modalSetup | nIterations | Liczba całkowita | 100 | Liczba iteracji |
| modalSetup | nModesToExtract | Liczba całkowita | 10 | Liczba wyznaczanych postaci |
| modalSetup | convergenceValue | Liczba | 1e-9 | Wartość zbieżności |
| modalSetup | mode | Liczba całkowita | 0 | Indeks bieżącej postaci |
| modalSetup | frequency | Liczba | 0 | Częstotliwość bieżącej postaci w `Hz` |
| meshSetup | variables | Tablica\<Ciąg znaków\> | pusta | Zmienne, według których zagęszczana jest siatka |
| meshSetup | minEdgeLength | Liczba | 0 | Najmniejsza długość krawędzi w `m` |
| meshSetup | maxEdgeLength | Liczba | 0 | Największa długość krawędzi w `m` |
| acousticSetup | analysisType | Liczba całkowita | 0 | 0 - nieustalona, 1 - harmoniczna |
| acousticSetup | frequencyStart | Liczba | 20 | Pierwsza częstotliwość w `Hz` |
| acousticSetup | frequencyStep | Liczba | 20 | Przyrost częstotliwości w `Hz` |
| acousticSetup | nFrequencies | Liczba całkowita | 1 | Liczba częstotliwości |
| acousticSetup | referencePressure | Liczba | 2e-5 | Ciśnienie odniesienia poziomu ciśnienia akustycznego w `Pa` |
| acousticSetup | frequencyIndex | Liczba całkowita | 0 | Indeks bieżącej częstotliwości |
| particleSetup | maximumSaturation | Liczba | 0 | Największe możliwe stężenie w `kg/m^3`, 0 oznacza brak ograniczenia |
| particleSetup | diffusionCoefficient | Liczba | 0 | Współczynnik dyfuzji w `m^2/s` |
| stressSetup | transientType | Liczba całkowita | 0 | 0 - dynamiczna, 1 - quasi-statyczna |
| stressSetup | hhtAlpha | Liczba | 0 | Współczynnik Hilbera-Hughesa-Taylora od -1/3 do 0 |
| stressSetup | lumpedMass | Wartość logiczna | false | Użyj skupionej macierzy mas |
| fluidSetup | turbulenceModel | Liczba całkowita | 0 | 0 - brak (laminarny), 1 - zerorównaniowy, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Liczba | 0.05 | Intensywność turbulencji na wlocie od 0 do 1, używana przez k-epsilon |
| fluidSetup | interfaceTracking | Wartość logiczna | false | Śledź granicę dwóch płynów |

## 9. Wyniki

Model, który nie został rozwiązany, nie potrzebuje tego obiektu.

### 9.1 Obiekt Results

| Pole | Typ | Opis |
|-------|------|-------------|
| nNodes | Liczba całkowita | Liczba węzłów, do których należą wyniki |
| nElements | Liczba całkowita | Liczba elementów, do których należą wyniki |
| variables | Tablica | Tablica obiektów Variable |
| supportReactions | Tablica | Tablica obiektów Support Reaction |
| appliedLoad | Wektor | Całkowite przyłożone obciążenie w `N` |

Rozmiary `nNodes` i `nElements` są podczas otwierania pliku pobierane z siatki. Zmienna, której liczba wartości nie odpowiada siatce, jest usuwana.

### 9.2 Obiekt Variable

| Pole | Typ | Wymagane | Opis |
|-------|------|----------|-------------|
| type | Ciąg znaków | Tak | Typ zmiennej, zobacz [Zmienne](#11-zmienne) |
| applyType | Liczba całkowita | Tak | Do czego należą wartości: 1 - węzły, 2 - elementy |
| name | Ciąg znaków | Tak | Nazwa zmiennej |
| units | Ciąg znaków | Tak | Jednostki zmiennej |
| vectors | Tablica | Tak | Jeden obiekt dla skalara, trzy (x, y, z) dla wektora |
| data | Obiekt | Nie | Ustawienia wyświetlania zmiennej |

Każdy obiekt w `vectors` ma pola `name` (Ciąg znaków), `units` (Ciąg znaków) i `values` (Tablica\<Liczba\>) z jedną wartością dla każdego węzła lub elementu.

Obiekt `data` ma pola:

| Pole | Typ | Opis |
|-------|------|-------------|
| minDisplayValue | Liczba | Najmniejsza wyświetlana wartość |
| maxDisplayValue | Liczba | Największa wyświetlana wartość |
| displayValueRange | Wartość logiczna | Pokaż zakres wartości |
| valueRangeName | Ciąg znaków | Nazwa zakresu wartości |
| scale | Liczba | Skala wektorów lub deformacji |

### 9.3 Obiekt Support Reaction

| Pole | Typ | Opis |
|-------|------|-------------|
| entityType | Liczba całkowita | Rodzaj encji podpierającej: 1 - punkt, 2 - linia, 4 - powierzchnia, 8 - objętość |
| name | Ciąg znaków | Nazwa encji podpierającej |
| force | Wektor | Siła reakcji w `N` |

## 10. Typy problemów

| Typ | Nazwa | Kod |
|------|------|------|
| `prb-acoustics` | Acoustics | 1 |
| `prb-contaminant` | Contaminant dispersion | 2 |
| `prb-electrostatics` | Electro-statics | 4 |
| `prb-magnetostatics` | Magneto-statics | 8 |
| `prb-fluid` | Incompressible viscous flow | 16 |
| `prb-fluid-heat` | Heat transfer in fluids | 32 |
| `prb-heat` | Heat transfer | 64 |
| `prb-radiative_heat` | Radiative heat transfer | 128 |
| `prb-stress` | Stress analysis | 256 |
| `prb-stress-modal` | Modal analysis | 512 |
| `prb-potential` | Flow through porous media | 1024 |
| `prb-wave` | Wave - general | 2048 |
| `prb-mesh` | Mesh reconstruction | 4096 |

_Uwaga: Ogólny problem falowy (`prb-wave`) jest zarezerwowany i aplikacja go nie oferuje._

Kod jest używany w `problemTypeMask`. Na przykład 96 (32 + 64) oznacza zarówno wymianę ciepła w płynach, jak i wymianę ciepła.

## 11. Zmienne

| Typ | Nazwa | Jednostki |
|------|------|-------|
| `var-acceleration` | Acceleration | `m/s^2` |
| `var-acceleration_x` | Acceleration in X direction | `m/s^2` |
| `var-acceleration_y` | Acceleration in Y direction | `m/s^2` |
| `var-acceleration_z` | Acceleration in Z direction | `m/s^2` |
| `var-acoustic_absorption_coefficient` | Acoustic absorption coefficient | - |
| `var-acoustic_damping_factor` | Acoustic damping factor | `1/s` |
| `var-acoustic_impedance` | Acoustic impedance | `Pa*s/m` |
| `var-acoustic_intensity` | Acoustic intensity | `W/m^2` |
| `var-acoustic_particle_velocitty` | Acoustic particle velocity | `m/s` |
| `var-acoustic_phase` | Acoustic phase | `Deg` |
| `var-acoustic_pressure` | Acoustic pressure | `Pa` |
| `var-acoustic_sound_pressure_level` | Sound pressure level | `dB` |
| `var-charge_density` | Charge density | `C/m^3` |
| `var-convection_coefficient` | Convection coefficient | `W/(m^2*K)` |
| `var-current_density` | Current density | `A/m^2` |
| `var-current_density_x` | Current density in X direction | `A/m^2` |
| `var-current_density_y` | Current density in Y direction | `A/m^2` |
| `var-current_density_z` | Current density in Z direction | `A/m^2` |
| `var-density` | Density | `kg/m^3` |
| `var-displacement` | Displacement | `m` |
| `var-displacement_x` | Displacement in X direction | `m` |
| `var-displacement_y` | Displacement in Y direction | `m` |
| `var-displacement_z` | Displacement in Z direction | `m` |
| `var-dynamic_viscosity` | Dynamic viscosity | `kg/(m*s)` |
| `var-electric_energy` | Electric energy | `J/m^3` |
| `var-electric_field` | Electric field | `V/m` |
| `var-electric_field_x` | Electric field in X direction | `V/m` |
| `var-electric_field_y` | Electric field in Y direction | `V/m` |
| `var-electric_field_z` | Electric field in Z direction | `V/m` |
| `var-electric_potential` | Electric potential | `V` |
| `var-electrical_conductivity` | Electrical conductivity | `S/m` |
| `var-electrical_resistivity` | Electrical resistivity | `V*m/A` |
| `var-emissivity` | Emissivity | - |
| `var-fluid_temperature` | Fluid temperature | `K` |
| `var-frequency` | Frequency | `Hz` |
| `var-force` | Force | `N` |
| `var-force_x` | Force in X direction | `N` |
| `var-force_y` | Force in Y direction | `N` |
| `var-force_z` | Force in Z direction | `N` |
| `var-force_unit_area` | Force per unit area | `N/m^2` |
| `var-force_unit_area_x` | Force per unit area in X direction | `N/m^2` |
| `var-force_unit_area_y` | Force per unit area in Y direction | `N/m^2` |
| `var-force_unit_area_z` | Force per unit area in Z direction | `N/m^2` |
| `var-g_acceleration` | Gravitational acceleration | `m/s^2` |
| `var-g_acceleration_x` | Gravitational acceleration in X direction | `m/s^2` |
| `var-g_acceleration_y` | Gravitational acceleration in Y direction | `m/s^2` |
| `var-g_acceleration_z` | Gravitational acceleration in Z direction | `m/s^2` |
| `var-heat_capacity` | Heat capacity | `J/(kg*K)` |
| `var-heat` | Heat | `W` |
| `var-heat_flux` | Heat flux | `W/m^2` |
| `var-heat_flux_x` | Heat flux in X direction | `W/m^2` |
| `var-heat_flux_y` | Heat flux in Y direction | `W/m^2` |
| `var-heat_flux_z` | Heat flux in Z direction | `W/m^2` |
| `var-heat_radiation` | Heat - radiation part | `W/m^2` |
| `var-heat_rate_area` | Heat per unit area | `W/m^2` |
| `var-heat_rate_volume` | Heat per unit volume | `W/m^3` |
| `var-heat_transfer_coefficientt` | Heat transfer coefficient | `W/(m^2*K)` |
| `var-hydraulic_diameter` | Hydraulic diameter | `m` |
| `var-iteration` | Iteration | - |
| `var-joule_heat` | Joule heat | `W/m^3` |
| `var-magnetic_field` | Magnetic field | `T` |
| `var-magnetic_field_x` | Magnetic field in X direction | `T` |
| `var-magnetic_field_y` | Magnetic field in Y direction | `T` |
| `var-magnetic_field_z` | Magnetic field in Z direction | `T` |
| `var-mass_flow_rate` | Mass flow rate | `kg/s` |
| `var-mass_flow_rate_x` | Mass flow rate in X direction | `kg/s` |
| `var-mass_flow_rate_y` | Mass flow rate in Y direction | `kg/s` |
| `var-mass_flow_rate_z` | Mass flow rate in Z direction | `kg/s` |
| `var-modulus_of_elasticity` | Modulus of elasticity | `Pa` |
| `var-particle_ambient_concentration` | Ambient particle concentration | `kg/m^3` |
| `var-particle_concentration` | Particle concentration | `kg/m^3` |
| `var-particle_flux` | Particle flux | `kg/(m^2*s)` |
| `var-particle_mass_transfer_coefficient` | Mass transfer coefficient | `m/s` |
| `var-particle_rate` | Particle rate | `kg/(m^3*s)` |
| `var-patch_area` | Patch area | `m^2` |
| `var-patch_size` | Patch size | - |
| `var-permeability_to_fluids` | Permeability to fluids | `m^2` |
| `var-pressure` | Pressure | `Pa` |
| `var-poisson_ratio` | Poisson ratio | - |
| `var-potential` | Potential | - |
| `var-potential_imaginary` | Potential (imaginary part) | - |
| `var-potential_velocity` | Potential / s | `1/s` |
| `var-potential_acceleration` | Potential / s^2 | `1/s^2` |
| `var-radiation_emitter` | Radiation emitter | - |
| `var-radiation_receiver` | Radiation receiver | - |
| `var-rayleigh_mass_damping` | Rayleigh mass damping coefficient | `1/s` |
| `var-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient | `s` |
| `var-relative_permittivity` | Relative permittivity | - |
| `var-relative_saturation` | Relative saturation | - |
| `var-separation_angle` | Separation angle | `Deg` |
| `var-sound_speed` | Speed of sound | `m/s` |
| `var-stress` | Stress | `Pa` |
| `var-stress_x` | Normal stress in X direction | `Pa` |
| `var-stress_y` | Normal stress in Y direction | `Pa` |
| `var-stress_z` | Normal stress in Z direction | `Pa` |
| `var-stress_xy` | Shear stress in XY plane | `Pa` |
| `var-stress_xz` | Shear stress in XZ plane | `Pa` |
| `var-stress_yz` | Shear stress in YZ plane | `Pa` |
| `var-stress_von_mises` | Von Mises stress | `Pa` |
| `var-stress_normal` | Normal stress | `Pa` |
| `var-stress_shear` | Shear stress | `Pa` |
| `var-structural_acceleration` | Structural acceleration | `m/s^2` |
| `var-structural_velocity` | Structural velocity | `m/s` |
| `var-structural_velocity_x` | Structural velocity in X direction | `m/s` |
| `var-structural_velocity_y` | Structural velocity in Y direction | `m/s` |
| `var-structural_velocity_z` | Structural velocity in Z direction | `m/s` |
| `var-temperature` | Temperature | `K` |
| `var-thermal_conductivity` | Thermal conductivity | `W/(m*K)` |
| `var-thermal_expansion_coefficient` | Thermal expansion coefficient | `1/K` |
| `var-time` | Time | `s` |
| `var-turbulent_dissipation_rate` | Turbulent dissipation rate | `m^2/s^3` |
| `var-turbulent_kinetic_energy` | Turbulent kinetic energy | `m^2/s^2` |
| `var-turbulent_viscosity` | Turbulent viscosity | `kg/(m*s)` |
| `var-velocity` | Velocity | `m/s` |
| `var-velocity_x` | Velocity in X direction | `m/s` |
| `var-velocity_y` | Velocity in Y direction | `m/s` |
| `var-velocity_z` | Velocity in Z direction | `m/s` |
| `var-vof` | Volume fraction | `%` |
| `var-volume_flow_rate` | Volumetric flow rate | `m^3/s` |
| `var-wave_displacement` | Wave displacement | - |
| `var-weight` | Weight | `kg` |
| `var-y_plus` | Dimensionless wall distance y+ | `N/A` |
| `var-length` | Length | `m` |
| `var-area` | Area | `m^2` |
| `var-volume` | Volume | `m^3` |

_Uwaga: Identyfikatory `var-acoustic_particle_velocitty` i `var-heat_transfer_coefficientt` są częścią formatu pliku wraz ze swoją pisownią._

## 12. Przykład

Poniżej znajduje się przykład stalowego czworościanu z zadaną temperaturą na jednej ze ścian, przygotowanego do obliczenia wymiany ciepła:

```json
{
    "name": "Tetrahedron",
    "nodes": [
        { "x": 0.0, "y": 0.0, "z": 0.0 },
        { "x": 1.0, "y": 0.0, "z": 0.0 },
        { "x": 0.0, "y": 1.0, "z": 0.0 },
        { "x": 0.0, "y": 0.0, "z": 1.0 }
    ],
    "elements": [
        { "type": "elem-triangle1", "nodeIDs": [0, 2, 1] },
        { "type": "elem-tetrahedron1", "nodeIDs": [0, 1, 2, 3] }
    ],
    "surfaces": [
        {
            "name": "Heated face",
            "data": { "visible": true },
            "elementIDs": [0],
            "thickness": 0.0,
            "boundaryConditions": [
                {
                    "type": "bc-temperature",
                    "name": "Temperature",
                    "components": [
                        {
                            "type": "var-temperature",
                            "keyType": "var-time",
                            "table": [ { "key": 0.0, "value": 350.0 } ]
                        }
                    ],
                    "problemTypeMask": 96,
                    "applyOnPoint": true,
                    "applyOnLine": true,
                    "applyOnSurface": true,
                    "applyOnVolume": true,
                    "explicit": true,
                    "optional": false,
                    "hasLocalDirection": false
                }
            ]
        }
    ],
    "volumes": [
        {
            "name": "Body",
            "data": { "visible": true },
            "elementIDs": [1],
            "material": {
                "name": "Steel",
                "state": "3",
                "properties": [
                    { "type": "prop-density", "table": [ { "key": 293.15, "value": 7850 } ] },
                    { "type": "prop-emissivity", "table": [ { "key": 293.15, "value": 0.7 } ] },
                    { "type": "prop-heat_capacity", "table": [ { "key": 293.15, "value": 440 } ] },
                    { "type": "prop-thermal_conductivity", "table": [ { "key": 293.15, "value": 50 } ] }
                ]
            }
        }
    ],
    "problem": {
        "taskTree": {
            "problemType": "",
            "children": [
                { "problemType": "prb-heat" }
            ]
        }
    }
}
```

## 13. Uwagi dotyczące implementacji

**Spójność:** Plik jest odrzucany, jeśli element ma nieznany typ lub niewłaściwą liczbę węzłów albo jeśli `nodeIDs` lub `elementIDs` zawierają indeks, który nie istnieje. Nieprawidłowe indeksy w `elementGroupIDs` są usuwane. Encje mogą zawierać tylko elementy swojego rodzaju.

**Kompresja:** Plik z rozszerzeniem `.json.gz` to ten sam JSON skompresowany programem gzip, zwykle do około jednej czwartej rozmiaru. Można go rozpakować popularnymi narzędziami. Aplikacja zapisuje go, gdy *Układ pliku JSON* w *Ustawieniach aplikacji* ma wartość *Skompresowany* lub gdy w oknie zapisu wybrano "Skompresowane pliki modelu JSON".

**Rekordy:** Każdy krok czasowy, mod lub częstotliwość rozwiązania zależnego od czasu, modalnego lub harmonicznego jest zapisywana w osobnym pliku, np. `model-00000012.json`. Plik modelu `model.json` to cały model z wynikami ostatniego zapisanego rekordu. Model bez takiego rozwiązania to jeden plik.

**Nieznane typy:** Poza typami elementów nieznany identyfikator typu nie jest zgłaszany jako błąd. Jest zastępowany typem "none", np. `var-none`.

**Nieznana zawartość:** Nieznane klucze są ignorowane i zostają utracone podczas zapisywania modelu.

**Kolejność kluczy:** Kolejność kluczy nie ma znaczenia. Biblioteka zapisuje wszystkie klucze w kolejności alfabetycznej.
