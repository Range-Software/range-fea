# Konfiguruj solver macierzowy problemów

Konfiguruje szczegóły solvera macierzowego dla wybranego modelu. Opcje mogą się różnić w zależności od zastosowanego **typu problemu**.

Solver przekształca problem w duży układ równań liniowych, który rozwiązuje iteracyjnie. Stosowane są dwie metody:

- **CG** - na przykład ciepło, naprężenia, elektrostatyka i problemy potencjału.
- **GMRES** - na przykład przepływ płynu oraz ciepło lub cząstki unoszone przez płyn. Jej praca jest podzielona na **Liczba iteracji wewnętrznych** i **Liczba iteracji zewnętrznych**. Więcej iteracji wewnętrznych pomaga osiągnąć zbieżność, ale wymaga więcej pamięci.

Wspólne ustawienia:

- **Wartość zbieżności** - iteracje kończą się, gdy błąd spadnie poniżej tej wartości. Mniejsza wartość jest dokładniejsza, ale wolniejsza.
- **Częstotliwość wyjścia solvera** - jak często wypisywany jest postęp.

Wartości domyślne nadają się do większości problemów. Jeśli solver nie osiąga zbieżności, przed zwiększeniem liczby iteracji sprawdź jakość siatki i warunki brzegowe.
