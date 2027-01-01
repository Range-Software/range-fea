# Konfiguruj solver macierzowy problemów

Konfiguruje szczegóły solvera macierzowego dla wybranego modelu. Opcje mogą się różnić w zależności od zastosowanego **typu problemu**.

Solver przekształca problem w duży układ równań liniowych, który rozwiązuje iteracyjnie. Stosowane są dwie metody:

- **CG** - na przykład ciepło, naprężenia, elektrostatyka i problemy potencjału.
- **GMRES** - na przykład przepływ płynu, promieniowanie cieplne oraz ciepło lub cząstki unoszone przez płyn. Jej praca jest podzielona na **Liczba iteracji wewnętrznych** i **Liczba iteracji zewnętrznych**. Więcej iteracji wewnętrznych pomaga osiągnąć zbieżność, ale wymaga więcej pamięci. Domyślnie jest to 200 iteracji wewnętrznych. Ich liczba jest zmniejszana, co podaje dziennik, gdy zajęłyby więcej niż jedną czwartą pamięci komputera. Modele zapisane we wcześniejszych wersjach zachowują swoją liczbę, zwykle 10, co często jest za mało.

Wspólne ustawienia:

- **Wartość zbieżności** - iteracje kończą się, gdy błąd spadnie poniżej tej wartości. Błąd to reszta równań względem ich prawej strony (obciążenia, źródła i wartości zadane). Mniejsza wartość jest dokładniejsza, ale wolniejsza.
- **Częstotliwość wyjścia solvera** - jak często wypisywany jest postęp.

Wartości domyślne nadają się do większości problemów. Jeśli solver nie osiąga zbieżności, przed zwiększeniem liczby iteracji sprawdź jakość siatki i warunki brzegowe.

Dziennik solvera pokazuje ostrzeżenie, gdy iteracje kończą się z błędem powyżej wartości zbieżności. Wynik może być wtedy niedokładny. W grupie zadań z wieloma iteracjami ostrzeżenia z pierwszych iteracji nie szkodzą, jeśli ostatnie ich nie mają.
