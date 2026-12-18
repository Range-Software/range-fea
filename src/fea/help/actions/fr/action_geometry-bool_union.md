# Union

L'union est une opération booléenne entre deux surfaces sécantes dont le résultat est une seule surface.


Tous les éléments situés à l'intérieur d'une surface fermée sont supprimés.

Un nombre quelconque de surfaces peut être réuni en une fois, mais au moins deux doivent être sélectionnées dans l'arbre du modèle. Le résultat enferme l'espace de toutes les surfaces et les parois intérieures sont supprimées. Les entités surface sont conservées, ce qui permet de leur affecter des conditions aux limites différentes.

Toutes les surfaces sélectionnées doivent appartenir à un même modèle et chacune doit être fermée, sans trou. Si une surface n'est pas fermée, utilisez d'abord **Fermer le trou** ou **Fusionner les nœuds proches**.

Les éléments sécants sont d'abord découpés le long de l'intersection, puis les éléments inutiles sont supprimés. La modification peut être annulée avec **Annuler**.
