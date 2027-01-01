# Configurer le solveur matriciel des problèmes

Configure les détails du solveur matriciel pour le modèle sélectionné. Les options peuvent varier selon le **type de problème** appliqué.

Le solveur transforme un problème en un grand système d'équations linéaires, résolu par itérations. Deux méthodes sont utilisées :

- **CG** - par exemple chaleur, contraintes, électrostatique et problèmes de potentiel.
- **GMRES** - par exemple écoulement, rayonnement thermique, et chaleur ou particules transportées par un fluide. Son travail est divisé en **Nombre d'itérations internes** et **Nombre d'itérations externes**. Davantage d'itérations internes aident à atteindre la convergence, mais demandent plus de mémoire. La valeur par défaut est de 200 itérations internes. Leur nombre est réduit, ce que le journal signale, si elles devaient occuper plus d'un quart de la mémoire de l'ordinateur. Les modèles enregistrés par des versions antérieures conservent leur nombre, généralement 10, ce qui est souvent insuffisant.

Réglages communs :

- **Valeur de convergence** - les itérations s'arrêtent lorsque l'erreur passe sous cette valeur. L'erreur est le reste des équations par rapport à leur second membre (charges, sources et valeurs imposées). Une valeur plus petite est plus précise, mais plus lente.
- **Fréquence de sortie du solveur** - fréquence d'affichage de la progression.

Les valeurs par défaut conviennent à la plupart des problèmes. Si le solveur ne converge pas, vérifiez la qualité du maillage et les conditions aux limites avant d'augmenter le nombre d'itérations.

Le journal du solveur affiche un avertissement lorsque les itérations se terminent avec une erreur supérieure à la valeur de convergence. Le résultat peut alors être imprécis. Dans un groupe de tâches à plusieurs itérations, les avertissements des premières sont sans conséquence si les dernières n'en ont pas.
