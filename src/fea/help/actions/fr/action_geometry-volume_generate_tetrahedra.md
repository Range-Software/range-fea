# Générer un maillage tétraédrique

Génère un maillage volumique (tétraédrique).


Un **maillage volumique** est nécessaire pour la plupart des **types de problèmes**.


Le générateur de maillage 3D ne peut générer un maillage que si :
1. le modèle contient une surface fermée (étanche),
2. les éléments de surface ne se coupent pas entre eux.


Pour générer plusieurs maillages volumiques représentant un modèle de matériau composite, une surface de séparation doit être incluse.


## Interface

![Fenêtre Générer le maillage](image-Generate_mesh_dialog.png)

- **Vérifier l'intégrité de la surface** – utile lors de la génération d'un maillage 3D à partir d'un modèle surfacique. Détecte les erreurs et les problèmes potentiels du maillage de surface.
- **Reconstruire le maillage (réutiliser les nœuds actuels)** – conserve les nœuds actuels et n'en ajoute de nouveaux qu'en cas de besoin.
- **Conserver les résultats calculés** – tous les résultats calculés sont projetés/interpolés sur les nouveaux nœuds et éléments.
- **Maillage de qualité** – génère un maillage 3D conforme aux critères de qualité.
    - **Volume maximal des éléments** – volume maximal de chaque élément généré. Aucun élément ne doit avoir un volume supérieur à celui indiqué.
    - **Générer une fonction de taille de maillage** – à utiliser pour raffiner le maillage aux endroits où les résultats varient fortement.

L'image suivante montre la différence de résolution du maillage lorsque le maillage adaptatif est utilisé.

![Exemple de maillage adaptatif](image-Adaptive_mesh-example.png)
