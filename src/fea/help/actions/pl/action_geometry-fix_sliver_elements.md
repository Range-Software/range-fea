# Napraw elementy zdegenerowane

Wykrywa i automatycznie naprawia elementy zdegenerowane.

Element jest uznawany za zdegenerowany, gdy jego najmniejszy kąt jest mniejszy niż **Kąt degeneracji** lub gdy niektóre z jego węzłów narożnych pokrywają się.

* **Trójkąty i czworokąty** - najmniejszy kąt w wierzchołku.
* **Czworościany** - najmniejszy z kątów w wierzchołkach ich ścian i kątów dwuściennych między ścianami. Płaski czworościan zostanie znaleziony, nawet gdy wszystkie jego krawędzie mają podobną długość.

Element zdegenerowany jest naprawiany przez odwrócenie lub usunięcie jego krawędzi, tylko jeśli kształt powierzchni zostaje zachowany. Elementy, których nie można tak naprawić, są zachowywane, a ich liczba jest zapisywana w danych wyjściowych aplikacji; aby je usunąć, użyj polecenia **Przesiatkuj powierzchnię**.

Początkowy kąt to wartość, z jaką elementy zdegenerowane są wyróżniane w modelu, ustawiona w *Ustawieniach aplikacji* jako *Wyróżnij elementy zdegenerowane poniżej kąta* (domyślnie 5°). Podczas zmiany kąta okno pokazuje, ile elementów jest zdegenerowanych, oraz najmniejszy i medianowy kąt elementów w modelu.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  gdzie: α = najmniejszy kąt
```
