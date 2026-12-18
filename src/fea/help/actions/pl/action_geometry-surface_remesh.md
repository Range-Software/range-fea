# Przesiatkuj powierzchnię

Ta akcja zastępuje elementy zaznaczonych powierzchni elementami dobrze ukształtowanymi, małymi w obszarach zakrzywionych i dużymi w płaskich. Użyj jej przed wygenerowaniem siatki objętościowej, gdy powierzchnia zawiera wiele elementów zdegenerowanych, zwykle długich wąskich pasków na walcach i zaokrągleniach importowanych modeli. **Rekonstruuj powierzchnię** nie może ich usunąć, ponieważ zachowuje istniejące węzły i scala tylko płaskie obszary.

Krawędzie są dzielone, ściągane i odwracane, a węzły przesuwane wzdłuż pierwotnej powierzchni. Kształt zostaje zachowany w granicach **Maksymalne odchylenie**. Ostre krawędzie, granice między powierzchniami oraz węzły i krawędzie wspólne z innymi encjami (punktami, liniami, niezaznaczonymi powierzchniami) są zachowywane, zamknięte powierzchnie pozostają zamknięte i nie powstają nowe samoprzecięcia. Tam, gdzie nie da się tego osiągnąć, pozostają pierwotne elementy, a ich liczba jest zapisywana w wyjściu aplikacji.

* **Minimalna długość krawędzi** - docelowa długość krawędzi w obszarach silnie zakrzywionych.
* **Maksymalna długość krawędzi** - docelowa długość krawędzi w obszarach płaskich.
* **Maksymalne odchylenie** - maksymalna odległość między pierwotną a nową powierzchnią. Mniejsze wartości dają więcej elementów w obszarach zakrzywionych. Poniżej pokazywana jest wartość względem rozmiaru zaznaczonych powierzchni.
* **Kąt ostrej krawędzi** - zachowywane są krawędzie o większym kącie między normalnymi sąsiednich elementów.

Długości krawędzi są wartościami docelowymi: niektóre krawędzie są krótsze lub dłuższe tam, gdzie wymagają tego ostre krawędzie lub maksymalne odchylenie. Wartości domyślne są względne wobec rozmiaru zaznaczonych powierzchni. Aby uzyskać mniej elementów, zwiększ maksymalne odchylenie i minimalną długość krawędzi.

Zaznacz wszystkie powierzchnie bryły, aby przebudować także granice między nimi. Krawędzie wspólne z niezaznaczonymi powierzchniami nie są zmieniane, a obok nich mogą pozostać wąskie elementy. Przetwarzane są tylko trójkąty liniowe, a siatkę objętościową trzeba najpierw usunąć.
