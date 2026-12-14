# Opraviť deformované prvky

Detekuje a automaticky opraví deformované prvky.

Prvok sa považuje za degenerovaný, ak je jeho najmenší uhol menší ako **Uhol degenerovaného prvku**, alebo ak sa niektoré jeho rohové uzly zhodujú.

* **Trojuholníky a štvoruholníky** - najmenší uhol vo vrchole.
* **Štvorsteny** - najmenší z uhlov vo vrcholoch ich stien a z uhlov medzi ich stenami. Plochý štvorsten sa nájde, aj keď majú všetky jeho hrany podobnú dĺžku.

Degenerovaný prvok sa opraví zlúčením oboch uzlov jeho najkratšej hrany. Zlúčenie posúva uzly, takže sa tvar môže mierne zmeniť.

Predvolený uhol je hodnota, s ktorou sú degenerované prvky zvýraznené v modeli, nastavená v *Nastavenia aplikácie* ako *Zvýrazniť degenerované prvky pod uhlom* (predvolene 5°). Pri zmene uhla dialóg ukazuje, koľko prvkov je degenerovaných, a najmenší a mediánový uhol prvkov v modeli.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  kde: α = najmenší uhol
```
