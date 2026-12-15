# Remailler la surface

Cette action remplace les éléments des surfaces sélectionnées par des éléments bien formés, petits dans les zones courbes et grands dans les zones planes. Utilisez-la avant de générer un maillage volumique lorsqu'une surface contient de nombreux éléments dégénérés, typiquement de longues bandes étroites sur les cylindres et les congés des modèles importés.

La forme est préservée dans la limite de l'**Écart maximal**. Les arêtes vives, les bords des surfaces ainsi que les nœuds et arêtes partagés avec d'autres entités sont conservés, et les surfaces fermées restent fermées. Seuls les triangles linéaires sont traités et le maillage volumique doit d'abord être supprimé.

* **Longueur d'arête minimale** - longueur d'arête visée dans les zones fortement courbées.
* **Longueur d'arête maximale** - longueur d'arête visée dans les zones planes.
* **Écart maximal** - distance maximale entre la surface d'origine et la nouvelle surface. Des valeurs plus petites donnent plus d'éléments dans les zones courbes.
* **Angle d'arête vive** - les arêtes dont l'angle entre les normales des éléments voisins est plus grand sont conservées.

Sélectionnez toutes les surfaces d'un corps afin que les bords entre elles soient également remaillés.
