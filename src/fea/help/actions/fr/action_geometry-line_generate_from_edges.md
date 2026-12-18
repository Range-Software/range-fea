# Générer une ou des lignes à partir des arêtes de la surface

Génère des entités (éléments) ligne à partir des arêtes de la surface.

Des lignes sont créées sur les arêtes ouvertes des surfaces et sur celles où des éléments voisins se rejoignent avec un angle de 40° ou plus. Les arêtes des zones à courbure douce sont ignorées. L'action s'applique à tous les modèles sélectionnés.

Les nouvelles entités ligne utilisent les nœuds de la surface et y restent donc reliées. Elles permettent d'affecter des conditions de ligne, par exemple au bord d'une plaque. La modification peut être annulée avec **Annuler**.
