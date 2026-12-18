# Skaluj, przesuń, obróć

Stosuje operacje geometryczne do geometrii wybranego modelu.


Jeśli zaznaczono **Przeciągaj węzły**, można tworzyć powierzchnie przeciągnięte, wyciągnięte i obrotowe.

Wartości ustawia się na kartach **Skala**, **Obróć** i **Przesuń**. Jeśli są połączone, geometria jest najpierw obracana, potem skalowana, a na końcu przesuwana. Skalowanie przydaje się do przeliczania jednostek, na przykład skala 0,001 przelicza milimetry na metry.

**Zastosuj do** określa, które encje zostaną zmienione: wszystkie, wybrane w drzewie modelu, oznaczone w obszarze 3D lub widoczne. Jeśli zmieniana jest tylko część modelu, dostępne są następujące opcje:

- **Uwzględnij węzły wspólne** - przesuwane są także węzły wspólne z resztą modelu. W przeciwnym razie pozostają na swoim miejscu.
- **Odłącz/rozdziel węzły wspólne** - zmieniana część zostaje oddzielona od reszty modelu.
- **Przeciągaj węzły** - przestrzeń między pierwotnym a nowym położeniem jest wypełniana nowymi elementami. **Kroki przeciągania** to liczba ich warstw; kształty obrotowe wymagają więcej kroków, aby były gładkie.

Zmianę można cofnąć za pomocą **Cofnij**.
