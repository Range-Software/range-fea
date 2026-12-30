# Materiał

**Materiał** to zbiór właściwości materiałowych istotnych dla danego **typu problemu**. Wartości każdej właściwości materiałowej mogą zależeć od temperatury.

## Przypisywanie materiału

1. Zaznacz jedną lub więcej encji w **drzewie modelu**.
2. Otwórz zakładkę **Materiał** po prawej stronie okna głównego.
3. Zaznacz pole wyboru przed nazwą materiału, aby przypisać go do zaznaczonych encji.

![Materiał](image-Material.png)

Materiały zawierające wszystkie właściwości wymagane przez wybrane **typy problemów** są wyświetlane czcionką **pogrubioną**, wszystkie pozostałe materiały _kursywą_.

_Uwaga: Wszystkie encje modelu muszą mieć przypisany materiał._

## Właściwości materiału

Właściwości zaznaczonego materiału są wymienione w dolnej części zakładki **Materiał**. Wartość można edytować bezpośrednio w kolumnie **Wartość**. Przyciski **Dodaj** i **Usuń** pozwalają dodać lub usunąć właściwość.

Aby właściwość zależała od temperatury, rozwiń ją i kliknij **Edytuj wartości zależne od temperatury**, aby wprowadzić tabelę wartości dla zadanych temperatur. Właściwość z wartościami zależnymi od temperatury jest wyszarzona w kolumnie **Wartość** i można ją zmienić tylko w tej tabeli.

## Baza materiałów

Lista materiałów jest bazą danych wspólną dla wszystkich modeli. Każdy materiał jest zapisany we własnym pliku, pokazanym w kolumnie **Plik**. Przycisk **Nowy** tworzy nowy materiał, a przycisk **Usuń** usuwa zaznaczony. Zmiany właściwości materiału są zapisywane w bazie. Format pliku opisuje [Specyfikacja pliku JSON materiału](general_Material_JSON_specification.md).
