# Séparer les éléments sécants

Recherche les éléments de surface qui se coupent et les sépare (répare).

Les éléments qui se croisent sont découpés le long de leur intersection, de sorte que les surfaces y partagent nœuds et arêtes. Un maillage volumique correct ne peut pas être généré sur une surface contenant des éléments sécants.

**Nombre d'itérations** limite le nombre de répétitions de la recherche, car le découpage peut faire apparaître d'autres intersections. La valeur par défaut est 3. S'il reste des intersections, relancez l'action avec une valeur plus élevée. Vérifiez le résultat avec **Rechercher les éléments sécants**.

Le découpage peut créer des éléments petits ou étroits. Utilisez **Remailler la surface** pour les améliorer. La modification peut être annulée avec **Annuler**.
