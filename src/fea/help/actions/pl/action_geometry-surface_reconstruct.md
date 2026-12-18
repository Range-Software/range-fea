# Rekonstruuj powierzchnię

Ta akcja ponownie trianguluje zaznaczone powierzchnie. Scala elementy współpłaszczyznowe, usuwa węzły, które nie określają kształtu (węzły wewnątrz płaskich obszarów i na prostych krawędziach), oraz usuwa elementy bardzo małe i zdegenerowane.

Istniejące węzły nigdy nie są przesuwane; nowe węzły tworzy tylko opcja siatki wysokiej jakości. Węzły i krawędzie wspólne z innymi encjami (punktami, liniami, niezaznaczonymi powierzchniami) są zachowywane, zamknięte powierzchnie pozostają zamknięte i nie powstają nowe samoprzecięcia. Przetwarzane są tylko trójkąty liniowe, a siatkę objętościową trzeba najpierw usunąć.

* **Tolerancja kąta** - maksymalny kąt między normalnymi elementów współpłaszczyznowych i między kierunkami krawędzi współliniowych.
* **Tolerancja odległości** - maksymalna odległość węzła od płaszczyzny (prostej), przy której jest uznawany za współpłaszczyznowy (współliniowy).
* **Minimalna długość krawędzi** - krawędzie krótsze od tej wartości są ściągane. Szczegóły mniejsze od tej wartości mogą zniknąć.
* **Kąt degeneracji** - elementy, których najmniejszy kąt jest poniżej tej wartości, są uznawane za zdegenerowane.
* **Triangulacja Delaunaya** - na koniec wykonuje triangulację Delaunaya powierzchni: krawędzie, dla których suma przeciwległych kątów przekracza 180 stopni, są odwracane, o ile kształt zostaje zachowany w granicach tolerancji odległości.
* **Siatka wysokiej jakości (wstaw węzły)** - wstawia nowe węzły (zagęszczanie Delaunaya) tak, aby najmniejszy kąt elementów wynosił co najmniej **Kąt jakości**, a krawędzie nie były dłuższe niż **Maksymalna długość krawędzi** (zero oznacza brak ograniczenia). Nowe węzły są umieszczane na istniejącej powierzchni i na prostych krawędziach kształtu, więc kształt zostaje zachowany. Krawędzie wspólne z niezaznaczonymi encjami nie są dzielone. Zakrzywione powierzchnie złożone z pojedynczo nachylonych ścianek można poprawić tylko częściowo: wąskie ścianki dłuższe niż maksymalna długość krawędzi nie są dzielone, ponieważ ich części byłyby zdegenerowane. Użyj dla nich **Przesiatkuj powierzchnię**.

Domyślne tolerancje są względne wobec rozmiaru zaznaczonych powierzchni. Większe tolerancje dają bardziej uproszczone powierzchnie.

Aby ułatwić ocenę wartości, okno dialogowe pokazuje rozmiar zaznaczonych powierzchni, liczbę ich elementów oraz zakres i medianę długości ich krawędzi i najmniejszych kątów elementów. Pod każdą wartością podczas wpisywania pokazywane jest, co ona oznacza dla zaznaczonych powierzchni: ile sąsiednich elementów jest traktowanych jako współpłaszczyznowe, tolerancja odległości względem rozmiaru zaznaczonych powierzchni, ile krawędzi zostanie ściągniętych, ile elementów jest zdegenerowanych oraz ile elementów i krawędzi nie spełnia jeszcze kąta jakości i maksymalnej długości krawędzi.
