# Générer un maillage tétraédrique

Génère un maillage volumique (tétraédrique).


Un **maillage volumique** est nécessaire pour la plupart des **types de problème**.


Le générateur de maillage 3D ne peut générer un maillage que si :
1. le modèle contient une surface fermée (étanche),
2. les éléments de surface ne se coupent pas entre eux.

Une surface comportant de nombreux éléments effilés produit un grand nombre de petits éléments volumiques mal formés, et la génération peut durer très longtemps ou échouer. Si plus de 1 % des éléments sont effilés, un avertissement s'affiche avant la génération du maillage, avec la possibilité d'ouvrir d'abord **Remailler la surface**. Générez de nouveau le maillage volumique une fois le remaillage terminé.


Pour générer plusieurs maillages volumiques représentant un modèle de matériau composite, une surface de séparation doit être incluse.


Le maillage est généré par le générateur de maillage **Range**, développé dans le cadre de Range FEA. Il exige que les éléments de surface partagent des arêtes entières là où ils se touchent.

Pour les algorithmes du générateur Range, les critères de qualité, les limitations et un exemple détaillé, consultez [Générateur de maillage Range - Manuel théorique et guide de l'utilisateur](../../theory/fr/theory_range_mesh.md).

## Interface

![Fenêtre Générer le maillage](image-Generate_mesh_dialog.png)

- **Ordre des éléments** - ordre des éléments générés.
    - **Linéaire (premier ordre)** - éléments avec des nœuds aux sommets uniquement.
    - **Quadratique (second ordre)** - éléments avec un nœud supplémentaire au milieu de chaque arête : tétraèdres à 10 nœuds, triangles à 6 nœuds et lignes à 3 nœuds. Les arêtes restent droites, la forme du modèle ne change donc pas. Si le modèle possède déjà un maillage volumique, l'ordre de ses éléments est présélectionné.
- **Vérifier l'intégrité de la surface** - utile lors de la génération d'un maillage 3D à partir d'un modèle surfacique. Détecte les erreurs et les problèmes potentiels du maillage de surface.
- **Reconstruire le maillage (réutiliser les nœuds actuels)** - conserve les nœuds actuels et n'en ajoute de nouveaux qu'en cas de besoin.
- **Conserver les résultats calculés** - tous les résultats calculés sont projetés/interpolés sur les nouveaux nœuds et éléments.
- **Maillage de qualité** - génère un maillage 3D conforme aux critères de qualité.
    - **Volume maximal des éléments** - volume maximal de chaque élément généré. Aucun élément ne doit avoir un volume supérieur à celui indiqué. Sous le champ, la boîte de dialogue indique la longueur d'arête d'un tétraèdre régulier de ce volume et une plage estimée du nombre d'éléments générés (en général environ deux fois le volume enfermé divisé par le volume maximal des éléments). Les parties minces, les petits détails et une triangulation de surface fine donnent plus d'éléments que l'estimation.
    - **Générer une fonction de taille de maillage** - raffine là où le résultat sélectionné varie rapidement par unité de distance, y compris lorsque la direction d'un vecteur change. Les régions à valeur constante ou à gradient négligeable utilisent la plus grande taille demandée. Le volume maximal des éléments et les critères de qualité restent applicables ; utilisez une limite de volume grossière ou `0` pour laisser le champ de taille déterminer la résolution.

L'image suivante montre la différence de résolution du maillage lorsque le maillage adaptatif est utilisé.

![Exemple de maillage adaptatif](image-Adaptive_mesh-example.png)
