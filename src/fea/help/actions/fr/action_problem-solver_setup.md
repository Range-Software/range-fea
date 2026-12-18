# Configurer le solveur matriciel des problèmes

Configure les détails du solveur matriciel pour le modèle sélectionné. Les options peuvent varier selon le **type de problème** appliqué.

Le solveur transforme un problème en un grand système d'équations linéaires, résolu par itérations. Deux méthodes sont utilisées :

- **CG** - par exemple chaleur, contraintes, électrostatique et problèmes de potentiel.
- **GMRES** - par exemple écoulement et chaleur ou particules transportées par un fluide. Son travail est divisé en **Nombre d'itérations internes** et **Nombre d'itérations externes**. Davantage d'itérations internes aident à atteindre la convergence, mais demandent plus de mémoire.

Réglages communs :

- **Valeur de convergence** - les itérations s'arrêtent lorsque l'erreur passe sous cette valeur. Une valeur plus petite est plus précise, mais plus lente.
- **Fréquence de sortie du solveur** - fréquence d'affichage de la progression.

Les valeurs par défaut conviennent à la plupart des problèmes. Si le solveur ne converge pas, vérifiez la qualité du maillage et les conditions aux limites avant d'augmenter le nombre d'itérations.
