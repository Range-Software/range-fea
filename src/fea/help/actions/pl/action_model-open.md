# Otwórz model
Otwiera wcześniej zapisany model.

Oprócz plików modelu Range można otworzyć także geometrię w formatach RAW, STL i STEP (*.step, *.stp). Bryły i powłoki z plików STEP są triangulowane, każda bryła staje się osobną powierzchnią, a współrzędne są przeliczane na metry.

Otwarty model jest dodawany do bieżącej sesji, a już otwarte modele pozostają otwarte. Jeśli plik utworzono w nowszej wersji programu, wymagane jest potwierdzenie, ponieważ niektóre dane mogą zostać odczytane nieprawidłowo.

Po otwarciu zaimportowanej geometrii warto ją sprawdzić za pomocą **Znajdź elementy przecinające się** i **Znajdź elementy zdegenerowane**. Pliki RAW i STL nie zawierają jednostek, a ich współrzędne są traktowane jako metry; do przeliczenia służy **Skaluj, przesuń, obróć**.
