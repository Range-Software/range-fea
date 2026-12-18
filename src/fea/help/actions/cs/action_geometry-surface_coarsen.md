# Zhrubit povrch

Tato akce zjednoduší vybrané povrchy odstraněním malých prvků. Prvek, jehož nejkratší hrana je kratší než **Délka hrany** nebo jehož plocha je menší než **Plocha prvku**, se odstraní sloučením obou uzlů jeho nejkratší hrany. Postup se opakuje, dokud nezbude žádný prvek, který by bylo možné odstranit.

Tvar povrchu se může změnit o polovinu hodnoty **Délka hrany** (nebo hrany rovnostranného trojúhelníku s plochou **Plocha prvku**, je-li delší). Prvky zůstanou zachovány, pokud by jejich odstranění změnilo tvar více, přeložilo povrch nebo jej roztrhlo; jejich počet se zapíše do výstupu aplikace. Ke zjednodušení povrchu beze změny tvaru použijte **Rekonstruovat povrch**. K nahrazení špatně tvarovaných prvků použijte **Přesíťovat povrch**.

* **Délka hrany** - odstraní se prvky, jejichž nejkratší hrana je kratší než tato hodnota.
* **Plocha prvku** - odstraní se prvky s plochou menší než tato hodnota.

Aby bylo možné hodnoty lépe posoudit, dialog zobrazuje velikost vybraných povrchů, počet jejich prvků a rozsah a medián nejkratších hran a ploch prvků. Pod každou hodnotou se během psaní zobrazuje, kolik prvků je pod ní, a u plochy také hrana rovnostranného trojúhelníku s touto plochou. Zobrazí se i počet prvků odstraněných v prvním průchodu; v dalších průchodech mohou být odstraněny další, protože sloučené uzly mění své okolí, a některé prvky mohou zůstat zachovány.
