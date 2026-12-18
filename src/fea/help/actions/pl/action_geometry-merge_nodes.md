# Scal węzły

Scala oznaczone węzły w jeden węzeł.

Najpierw oznacz węzły w obszarze 3D: przytrzymaj **Ctrl + Alt** (**⌘ Command + ⌥ Option** w systemie macOS) i kliknij je. Muszą być oznaczone co najmniej dwa węzły tego samego modelu. Jeśli węzły oznaczono w kilku modelach, są scalane w każdym modelu osobno.

Powstały węzeł zostaje umieszczony w środku wszystkich scalonych węzłów, a połączone z nimi elementy rozciągają się do niego. Elementy, których węzły się pokryją, zmieniają się w prostszy typ, na przykład trójkąt w linię. Takie elementy są przenoszone do osobnej encji o nazwie **Downgraded**.

Akcja przydaje się do ręcznego zamknięcia wąskiej szczeliny lub usunięcia drobnego elementu. Aby scalić wszystkie węzły leżące bliżej niż podana odległość, użyj **Scal bliskie węzły**. Zmianę można cofnąć za pomocą **Cofnij**.
