# Generovat čtyřstěnnou síť

Generuje objemovou (čtyřstěnnou) síť.


**Objemová síť** je potřebná pro většinu **typů úloh**.


Generátor 3D sítě dokáže síť vygenerovat, pouze pokud:
1. Model obsahuje uzavřený (vodotěsný) povrch.
2. Prvky povrchu se navzájem neprotínají.

Povrch s mnoha degenerovanými (jehlicovitými) prvky vede k velkému počtu malých a špatně tvarovaných objemových prvků a generování může trvat velmi dlouho nebo selhat. Je-li degenerovaných více než 1 % prvků, zobrazí se před generováním sítě upozornění s možností nejprve otevřít **Přesíťovat povrch**. Po dokončení přesíťování vygenerujte objemovou síť znovu.


Má-li být model z kompozitního materiálu reprezentován několika objemovými sítěmi, musí obsahovat dělicí povrch.


Síť vytváří generátor sítě **Range**, vyvinutý jako součást Range FEA. Vyžaduje, aby prvky povrchu v místech dotyku sdílely celé hrany.

Algoritmy generátoru Range, kritéria kvality, omezení a vypracovaný příklad najdete v dokumentu [Generátor sítě Range - Teoretická příručka a uživatelská příručka](../../theory/cs/theory_range_mesh.md).

## Uživatelské rozhraní

![Dialog generování sítě](image-Generate_mesh_dialog.png)

- **Řád prvků** - řád generovaných prvků.
    - **Lineární (první řád)** - prvky s uzly pouze ve vrcholech.
    - **Kvadratické (druhý řád)** - prvky s dalším uzlem uprostřed každé hrany: 10uzlové čtyřstěny, 6uzlové trojúhelníky a 3uzlové čáry. Hrany zůstávají rovné, takže tvar modelu se nemění. Pokud model již má objemovou síť, předvolí se řád jejích prvků.
- **Zkontrolovat celistvost povrchu** - užitečné při generování 3D sítě z povrchového modelu. Dokáže odhalit chyby povrchové sítě a možné problémy.
- **Znovu vytvořit síť (zachovat stávající uzly)** - zachová stávající uzly a nové přidá jen v případě potřeby.
- **Ponechat vypočtené výsledky** - všechny vypočtené výsledky se namapují/interpolují na nové uzly a prvky.
- **Kvalitní síť** - vygeneruje 3D síť splňující kritéria kvality.
    - **Maximální objem prvku** - maximální objem každého vygenerovaného prvku. Žádný prvek by neměl mít větší objem, než je zadáno. Pod polem dialog zobrazuje délku hrany pravidelného čtyřstěnu s tímto objemem a odhadovaný rozsah počtu vygenerovaných prvků (typicky přibližně dvojnásobek uzavřeného objemu děleného maximálním objemem prvku). Tenké části, malé detaily a jemná triangulace povrchu vedou k většímu počtu prvků, než je odhad.
    - **Generovat funkci velikosti sítě** - zjemní síť tam, kde se vybraný výsledek na jednotku vzdálenosti rychle mění, včetně změn směru vektoru. Oblasti s konstantním výsledkem nebo zanedbatelným gradientem použijí největší požadovanou velikost. Maximální objem prvku a kritéria kvality platí nadále; má-li rozlišení řídit pole velikosti, použijte hrubý limit objemu nebo `0`.

Následující obrázek ukazuje rozdíl v rozlišení sítě při použití adaptivního síťování.

![Příklad adaptivní sítě](image-Adaptive_mesh-example.png)
