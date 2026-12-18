# Simplifier la surface

Cette action simplifie les surfaces sélectionnées en supprimant les petits éléments. Un élément dont l'arête la plus courte est plus courte que **Longueur d'arête**, ou dont l'aire est inférieure à **Aire de l'élément**, est supprimé en fusionnant les deux nœuds de son arête la plus courte. L'opération est répétée jusqu'à ce qu'aucun élément de ce type ne puisse plus être supprimé.

La forme de la surface peut changer de la moitié de **Longueur d'arête** (ou de l'arête d'un triangle équilatéral d'aire **Aire de l'élément**, si elle est plus longue). Les éléments sont conservés si leur suppression modifiait davantage la forme, repliait la surface ou la déchirait ; leur nombre est écrit dans la sortie de l'application. Pour simplifier une surface sans changer sa forme, utilisez **Reconstruire la surface**. Pour remplacer des éléments mal formés, utilisez **Remailler la surface**.

* **Longueur d'arête** - les éléments dont l'arête la plus courte est inférieure à cette valeur sont supprimés.
* **Aire de l'élément** - les éléments dont l'aire est inférieure à cette valeur sont supprimés.

Pour situer les valeurs, la boîte de dialogue indique la taille des surfaces sélectionnées, le nombre de leurs éléments, ainsi que la plage et la médiane des arêtes les plus courtes et des aires des éléments. Sous chaque valeur, elle indique pendant la saisie combien d'éléments se trouvent en dessous et, pour l'aire, l'arête d'un triangle équilatéral de cette aire. Le nombre d'éléments supprimés lors de la première passe est également affiché ; d'autres peuvent l'être lors des passes suivantes, car les nœuds fusionnés modifient leur voisinage, et certains éléments peuvent être conservés.
