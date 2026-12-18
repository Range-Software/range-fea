# Generuj siatkę czworościenną

Generuje siatkę objętościową (czworościenną).


**Siatka objętościowa** jest wymagana dla większości **typów problemów**.


Generator siatek 3D może wygenerować siatkę tylko wtedy, gdy:
1. Model zawiera zamkniętą (szczelną) powierzchnię.
2. Elementy powierzchni nie przecinają się wzajemnie.

Powierzchnia z wieloma elementami zdegenerowanymi prowadzi do powstania wielu małych i źle ukształtowanych elementów objętościowych, a generowanie może trwać bardzo długo lub się nie powieść. Jeśli zdegenerowanych jest ponad 1 % elementów, przed wygenerowaniem siatki wyświetlane jest ostrzeżenie z możliwością otwarcia najpierw **Przesiatkuj powierzchnię**. Po zakończeniu przebudowy siatki powierzchni wygeneruj siatkę objętościową ponownie.


Aby wygenerować kilka siatek objętościowych reprezentujących model materiału kompozytowego, należy uwzględnić powierzchnię rozdzielającą.


Siatkę tworzy generator siatki **Range**, opracowany jako część Range FEA. Wymaga on, aby elementy powierzchni w miejscach styku miały wspólne całe krawędzie.

Algorytmy generatora Range, kryteria jakości, ograniczenia i opracowany przykład opisuje [Generator siatki Range - Podręcznik teorii i przewodnik użytkownika](../../theory/pl/theory_range_mesh.md).

## Interfejs graficzny

![Okno Generuj siatkę](image-Generate_mesh_dialog.png)

- **Rząd elementów** - rząd generowanych elementów.
    - **Liniowe (pierwszego rzędu)** - elementy z węzłami tylko w wierzchołkach.
    - **Kwadratowe (drugiego rzędu)** - elementy z dodatkowym węzłem w środku każdej krawędzi: czworościany 10-węzłowe, trójkąty 6-węzłowe i linie 3-węzłowe. Krawędzie pozostają proste, więc kształt modelu się nie zmienia. Jeśli model ma już siatkę objętościową, wstępnie wybierany jest rząd jej elementów.
- **Sprawdź integralność powierzchni** - przydatne przy generowaniu siatki 3D z modelu powierzchniowego. Pozwala wykryć błędy i potencjalne problemy siatki powierzchni.
- **Odbuduj siatkę (użyj ponownie bieżących węzłów)** - zachowuje bieżące węzły i dodaje nowe tylko w razie potrzeby.
- **Zachowaj obliczone wyniki** - wszystkie obliczone wyniki zostaną przeniesione/interpolowane na nowe węzły i elementy.
- **Siatka wysokiej jakości** - generuje siatkę 3D spełniającą kryteria jakości.
    - **Maksymalna objętość elementu** - maksymalna objętość każdego generowanego elementu. Żaden element nie powinien mieć objętości większej od podanej. Pod polem okno pokazuje długość krawędzi czworościanu foremnego o tej objętości oraz szacowany zakres liczby generowanych elementów (zwykle około dwukrotność zamkniętej objętości podzielonej przez maksymalną objętość elementu). Cienkie części, małe szczegóły i gęsta triangulacja powierzchni dają więcej elementów, niż oszacowano.
    - **Generuj funkcję rozmiaru siatki** - zagęszcza siatkę tam, gdzie wybrany wynik szybko zmienia się na jednostkę odległości, także przy zmianach kierunku wektora. Obszary o stałej wartości lub pomijalnym gradiencie używają największego żądanego rozmiaru. Maksymalna objętość elementu i kryteria jakości nadal obowiązują; użyj dużego limitu objętości lub `0`, aby rozdzielczością sterowało pole rozmiaru.

Poniższy rysunek pokazuje różnicę w rozdzielczości siatki przy użyciu siatkowania adaptacyjnego.

![Przykład siatki adaptacyjnej](image-Adaptive_mesh-example.png)
