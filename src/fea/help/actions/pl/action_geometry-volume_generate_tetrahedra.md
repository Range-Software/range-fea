# Generuj siatkę czworościenną

Generuje siatkę objętościową (czworościenną).


**Siatka objętościowa** jest wymagana dla większości **typów problemów**.


Generator siatek 3D może wygenerować siatkę tylko wtedy, gdy:
1. Model zawiera zamkniętą (szczelną) powierzchnię.
2. Elementy powierzchni nie przecinają się wzajemnie.


Aby wygenerować kilka siatek objętościowych reprezentujących model materiału kompozytowego, należy uwzględnić powierzchnię rozdzielającą.


## Interfejs graficzny

![Okno Generuj siatkę](image-Generate_mesh_dialog.png)

- **Sprawdź integralność powierzchni** - przydatne przy generowaniu siatki 3D z modelu powierzchniowego. Pozwala wykryć błędy i potencjalne problemy siatki powierzchni.
- **Odbuduj siatkę (użyj ponownie bieżących węzłów)** - zachowuje bieżące węzły i dodaje nowe tylko w razie potrzeby.
- **Zachowaj obliczone wyniki** - wszystkie obliczone wyniki zostaną przeniesione/interpolowane na nowe węzły i elementy.
- **Siatka wysokiej jakości** - generuje siatkę 3D spełniającą kryteria jakości.
    - **Maksymalna objętość elementu** - maksymalna objętość każdego generowanego elementu. Żaden element nie powinien mieć objętości większej od podanej.
    - **Generuj funkcję rozmiaru siatki** - należy jej używać do zagęszczania siatki w miejscach, w których występują różnice w wynikach.

Poniższy rysunek pokazuje różnicę w rozdzielczości siatki przy użyciu siatkowania adaptacyjnego.

![Przykład siatki adaptacyjnej](image-Adaptive_mesh-example.png)
