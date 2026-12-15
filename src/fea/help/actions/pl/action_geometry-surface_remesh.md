# Przesiatkuj powierzchnię

Ta akcja zastępuje elementy wybranych powierzchni elementami dobrze ukształtowanymi, małymi w obszarach zakrzywionych i dużymi w płaskich. Użyj jej przed wygenerowaniem siatki objętościowej, gdy powierzchnia zawiera wiele elementów zdegenerowanych, zwykle długich wąskich pasów na walcach i zaokrągleniach importowanych modeli.

Kształt jest zachowywany w granicach **Maksymalnego odchylenia**. Ostre krawędzie, granice powierzchni oraz węzły i krawędzie wspólne z innymi obiektami są zachowywane, a powierzchnie zamknięte pozostają zamknięte. Przetwarzane są tylko trójkąty liniowe, a siatkę objętościową trzeba najpierw usunąć.

* **Minimalna długość krawędzi** - docelowa długość krawędzi w obszarach silnie zakrzywionych.
* **Maksymalna długość krawędzi** - docelowa długość krawędzi w obszarach płaskich.
* **Maksymalne odchylenie** - największa odległość między pierwotną a nową powierzchnią. Mniejsze wartości dają więcej elementów w obszarach zakrzywionych.
* **Kąt ostrej krawędzi** - krawędzie o większym kącie między normalnymi sąsiednich elementów są zachowywane.

Wybierz wszystkie powierzchnie bryły, aby przesiatkować także granice między nimi.
