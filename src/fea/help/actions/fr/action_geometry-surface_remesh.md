# Remailler la surface

Cette action remplace les éléments des surfaces sélectionnées par des éléments bien formés, petits dans les zones courbes et grands dans les zones planes. Utilisez-la avant de générer un maillage volumique lorsqu'une surface contient de nombreux éléments effilés, typiquement de longues bandes étroites sur les cylindres et les congés de modèles importés. **Reconstruire la surface** ne peut pas les supprimer, car cette action conserve les nœuds existants et ne fusionne que les zones planes.

Les arêtes sont divisées, contractées et basculées, et les nœuds sont déplacés le long de la surface d'origine. La forme est conservée dans la limite de **Écart maximal**. Les arêtes vives, les limites entre surfaces ainsi que les nœuds et arêtes partagés avec d'autres entités (points, lignes, surfaces non sélectionnées) sont conservés, les surfaces fermées restent fermées et aucune nouvelle auto-intersection n'est créée. Là où cela est impossible, les éléments d'origine sont conservés et leur nombre est écrit dans la sortie de l'application.

* **Longueur d'arête minimale** - longueur d'arête cible dans les zones fortement courbées.
* **Longueur d'arête maximale** - longueur d'arête cible dans les zones planes.
* **Écart maximal** - distance maximale entre la surface d'origine et la nouvelle. Des valeurs plus petites donnent plus d'éléments dans les zones courbes. La valeur rapportée à la taille des surfaces sélectionnées est affichée en dessous.
* **Angle d'arête vive** - les arêtes présentant un angle plus grand entre les normales des éléments voisins sont conservées.

Les longueurs d'arête sont des cibles : certaines arêtes sont plus courtes ou plus longues là où les arêtes vives ou l'écart maximal l'exigent. Les valeurs par défaut sont relatives à la taille des surfaces sélectionnées. Pour obtenir moins d'éléments, augmentez l'écart maximal et la longueur d'arête minimale.

Sélectionnez toutes les surfaces d'un corps, afin que les limites entre elles soient également remaillées. Les arêtes partagées avec des surfaces non sélectionnées ne sont pas modifiées, et des éléments étroits peuvent subsister à côté d'elles. Seuls les triangles linéaires sont traités et le maillage volumique doit d'abord être supprimé.
