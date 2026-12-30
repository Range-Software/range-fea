# Otwórz model
Otwiera wcześniej zapisany model.

Oprócz plików modelu Range można otworzyć także geometrię w formatach RAW, STL i STEP (*.step, *.stp). Bryły i powłoki z plików STEP są triangulowane, każda bryła staje się osobną powierzchnią, a współrzędne są przeliczane na metry.

Jeśli sesja zawiera już modele, program pyta, czy zastąpić je otwartym modelem (**Zastąp**), czy dodać go do nich (**Dodaj**). Zastąpione modele są zamykane, a ich niezapisane zmiany są tracone, ale dopiero po pomyślnym wczytaniu nowego modelu. Modeli nie można zastąpić, gdy solver jest uruchomiony. Jeśli plik utworzono w nowszej wersji programu, wymagane jest potwierdzenie, ponieważ niektóre dane mogą zostać odczytane nieprawidłowo.

Po otwarciu zaimportowanej geometrii warto ją sprawdzić za pomocą **Znajdź elementy przecinające się** i **Znajdź elementy zdegenerowane**. Pliki RAW i STL nie zawierają jednostek, a ich współrzędne są traktowane jako metry; do przeliczenia służy **Skaluj, przesuń, obróć**.
