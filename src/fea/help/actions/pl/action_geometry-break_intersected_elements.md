# Rozdziel elementy przecinające się

Wykrywa i rozdziela (naprawia) przecinające się elementy powierzchni.

Elementy, które się krzyżują, są dzielone wzdłuż przecięcia, dzięki czemu powierzchnie mają tam wspólne węzły i krawędzie. Na powierzchni z przecinającymi się elementami nie można poprawnie wygenerować siatki objętościowej.

**Liczba iteracji** ogranicza liczbę powtórzeń wyszukiwania, ponieważ podział może ujawnić kolejne przecięcia. Wartość domyślna to 3. Jeśli przecięcia pozostaną, uruchom akcję ponownie z większą wartością. Wynik sprawdź za pomocą **Znajdź elementy przecinające się**.

Podział może utworzyć małe lub wąskie elementy. Popraw je za pomocą **Przesiatkuj powierzchnię**. Zmianę można cofnąć za pomocą **Cofnij**.
