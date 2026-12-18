# Uprość powierzchnię

Ta akcja upraszcza zaznaczone powierzchnie przez usuwanie małych elementów. Element, którego najkrótsza krawędź jest krótsza niż **Długość krawędzi** lub którego pole jest mniejsze niż **Pole elementu**, zostaje usunięty przez scalenie obu węzłów jego najkrótszej krawędzi. Jest to powtarzane, dopóki można usunąć jakikolwiek taki element.

Kształt powierzchni może się zmienić o połowę wartości **Długość krawędzi** (albo krawędzi trójkąta równobocznego o polu **Pole elementu**, jeśli jest dłuższa). Elementy są zachowywane, jeśli ich usunięcie zmieniłoby kształt bardziej, złożyłoby powierzchnię lub ją rozerwało; ich liczba jest zapisywana w wyjściu aplikacji. Aby uprościć powierzchnię bez zmiany kształtu, użyj **Rekonstruuj powierzchnię**. Aby zastąpić źle ukształtowane elementy, użyj **Przesiatkuj powierzchnię**.

* **Długość krawędzi** - usuwane są elementy, których najkrótsza krawędź jest krótsza od tej wartości.
* **Pole elementu** - usuwane są elementy o polu mniejszym od tej wartości.

Aby ułatwić ocenę wartości, okno dialogowe pokazuje rozmiar zaznaczonych powierzchni, liczbę ich elementów oraz zakres i medianę najkrótszych krawędzi i pól elementów. Pod każdą wartością podczas wpisywania pokazywane jest, ile elementów leży poniżej niej, a dla pola także krawędź trójkąta równobocznego o tym polu. Pokazywana jest również liczba elementów usuniętych w pierwszym przebiegu; w kolejnych przebiegach mogą zostać usunięte następne, ponieważ scalone węzły zmieniają swoje otoczenie, a niektóre elementy mogą zostać zachowane.
