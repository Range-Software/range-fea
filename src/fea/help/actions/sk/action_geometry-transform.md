# Škálovanie, posun, rotácia

Aplikuje geometrické operácie na vybranú geometriu modelu.


Rozmetané, vytiahnuté a rotačné plochy možno vytvoriť, ak je zaškrtnutá možnosť **Rozmetať uzly**.

Hodnoty sa nastavujú v záložkách **Mierka**, **Otočiť** a **Presunúť**. Ak sa skombinujú, geometria sa najprv otočí, potom zmení mierku a nakoniec sa posunie. Zmena mierky je užitočná na prevod jednotiek, napríklad mierka 0,001 prevedie milimetre na metre.

**Použiť na** určuje, ktoré entity sa zmenia: všetky, vybrané v strome modelu, označené v 3D oblasti alebo viditeľné. Ak sa mení iba časť modelu, sú dostupné tieto možnosti:

- **Zahrnúť zdieľané uzly** - presunú sa aj uzly spoločné so zvyškom modelu. Inak zostanú na mieste.
- **Rozpojiť/rozdeliť zdieľané uzly** - menená časť sa oddelí od zvyšku modelu.
- **Natiahnuť uzly** - medzera medzi pôvodnou a novou polohou sa vyplní novými prvkami. **Počet krokov natiahnutia** je počet ich vrstiev; rotačné tvary potrebujú na hladkosť viac krokov.

Zmenu možno vrátiť akciou **Naspäť**.
