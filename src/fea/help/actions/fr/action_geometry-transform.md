# Mettre à l'échelle, translater, pivoter

Applique des opérations géométriques à la géométrie du modèle sélectionnée.


Si **Extruder les nœuds** est activé, il est possible de créer des surfaces balayées, extrudées et de révolution.

Les valeurs se règlent dans les onglets **Échelle**, **Pivoter** et **Translater**. Si elles sont combinées, la géométrie est d'abord tournée, puis mise à l'échelle et enfin translatée. La mise à l'échelle est utile pour convertir des unités : l'échelle 0,001 convertit par exemple des millimètres en mètres.

**Appliquer à** détermine les entités modifiées : toutes, celles sélectionnées dans l'arbre, celles pointées dans la zone 3D ou celles visibles. Les options suivantes sont disponibles si seule une partie du modèle est modifiée :

- **Inclure les nœuds partagés** - les nœuds partagés avec le reste du modèle sont aussi déplacés. Sinon, ils restent en place.
- **Détacher/séparer les nœuds partagés** - la partie modifiée est séparée du reste du modèle.
- **Extruder les nœuds** - l'espace entre la position d'origine et la nouvelle est rempli de nouveaux éléments. **Pas d'extrusion** est le nombre de leurs couches ; les formes de révolution demandent plus de pas pour être lisses.

La modification peut être annulée avec **Annuler**.
