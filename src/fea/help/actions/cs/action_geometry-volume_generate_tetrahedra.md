# Generovat čtyřstěnnou síť

Vygeneruje objemovou (čtyřstěnnou) síť.


**Objemová síť** je potřebná pro většinu **typů úloh**.


Generátor 3D sítě dokáže síť vygenerovat, pouze pokud:
1. Model obsahuje uzavřený (vodotěsný) povrch.
2. Prvky povrchu se navzájem neprotínají.


Má-li být kompozitní materiálový model reprezentován několika objemovými sítěmi, musí model obsahovat dělicí povrch.


## Uživatelské rozhraní

![Dialog generování sítě](image-Generate_mesh_dialog.png)

- **Zkontrolovat celistvost povrchu** – užitečné při generování 3D sítě z povrchového modelu. Dokáže odhalit chyby povrchové sítě a možné problémy.
- **Znovu vytvořit síť (zachovat stávající uzly)** – zachová stávající uzly a nové přidá jen v případě potřeby.
- **Ponechat vypočtené výsledky** – všechny vypočtené výsledky budou namapovány/interpolovány na nové uzly a prvky.
- **Kvalitní síť** – vygeneruje 3D síť splňující kritéria kvality.
    - **Maximální objem prvku** – maximální objem každého vygenerovaného prvku. Žádný prvek by neměl mít větší objem, než je zadáno.
    - **Generovat funkci velikosti sítě** – používá se ke zjemnění sítě v místech, kde se výsledky výrazně mění.

Následující obrázek ukazuje rozdíl v hustotě sítě při použití adaptivního síťování.

![Příklad adaptivní sítě](image-Adaptive_mesh-example.png)
