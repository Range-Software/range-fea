# Suma

Suma to operacja logiczna na dwóch przecinających się powierzchniach, której wynikiem jest jedna powierzchnia.


Wszystkie elementy znajdujące się wewnątrz zamkniętej powierzchni zostaną usunięte.

Jednocześnie można połączyć dowolną liczbę powierzchni, ale w drzewie modelu muszą być wybrane co najmniej dwie. Wynik obejmuje przestrzeń wszystkich powierzchni, a ściany wewnętrzne są usuwane. Encje powierzchni zostają zachowane, dlatego nadal można przypisać im różne warunki brzegowe.

Wszystkie wybrane powierzchnie muszą należeć do jednego modelu i każda z nich musi być zamknięta, bez otworów. Jeśli powierzchnia nie jest zamknięta, użyj najpierw **Zamknij otwór** lub **Scal bliskie węzły**.

Przecinające się elementy są najpierw dzielone wzdłuż przecięcia, a następnie usuwane są elementy zbędne. Zmianę można cofnąć za pomocą **Cofnij**.
