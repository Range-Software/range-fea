# Kresliť hexaeder

Nakreslí objekt **hexaeder**.


Objekt **hexaeder** je plošná entita zložená najmenej zo 6 **štvoruholníkových** prvkov.


Počet prvkov je definovaný počtom osových delení.

- **Poloha** - poloha kvádra v priestore.
- **X veľkosť**, **Y veľkosť**, **Z veľkosť** - rozmery v metroch. Rovnaké hodnoty vytvoria kocku.
- **X delení**, **Y delení**, **Z delení** - počet prvkov pozdĺž každej hrany.

Objekt obsahuje iba povrch. Na jeho vyplnenie objemovými prvkami použite **Generovať tetrahedrónovú sieť**.

Objekt sa najprv iba pripraví: zobrazí sa v 3D oblasti a v paneli **Kresliť objekt**, kde možno dvojitým kliknutím meniť jeho parametre. Pred pridaním možno pripraviť viac objektov. **OK** pridá všetky pripravené objekty do vybraných modelov, **Zrušiť** ich zahodí. Ak je zaškrtnuté **Zlúčiť blízke uzly**, uzly ležiace na rovnakom mieste sa zlúčia, takže nové objekty sa spoja s existujúcou geometriou.
