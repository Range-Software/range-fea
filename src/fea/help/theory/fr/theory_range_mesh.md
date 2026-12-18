# Générateur de maillage Range - Manuel théorique et guide de l'utilisateur

Ce document décrit le générateur de maillage tétraédrique de Range FEA,
`range-element-lib` : la géométrie qu'il accepte, les algorithmes utilisés pour
remplir cette géométrie d'éléments, la signification de ses réglages de qualité,
l'interface graphique et un exemple de maillage détaillé.

Le générateur **Range** est utilisé par **Générer un maillage 3D** pour produire
des maillages volumiques tétraédriques.

Le générateur prépare la discrétisation sur laquelle un problème physique est
résolu. Il ne résout aucune équation de champ, n'affecte pas de matériaux et
n'établit pas qu'une solution est indépendante de son maillage. Les manuels des
problèmes correspondants, tels que [Écoulement des fluides](theory_fluid.md) et
[Transfert de chaleur](theory_heat.md), expliquent ces parties d'une analyse.

**Sommaire**

1. [Fondements théoriques](#1-fondements-théoriques)
2. [Interface graphique](#2-interface-graphique)
3. [Tutoriel - mailler un cube unité](#3-tutoriel---mailler-un-cube-unité)
4. [Vérifier un maillage](#4-vérifier-un-maillage)
5. [Limitations et dépannage](#5-limitations-et-dépannage)
6. [Interface de la bibliothèque](#6-interface-de-la-bibliothèque)

---

## 1. Fondements théoriques

### 1.1 Domaine, géométrie d'entrée et contraintes

Soit `Omega` la région tridimensionnelle à mailler. Sa frontière est donnée par
des triangles plans. D'autres triangles peuvent séparer des matériaux ou des
sous-domaines à l'intérieur de `Omega`, et des arêtes prescrites peuvent
représenter des lignes ou des détails géométriques qui doivent survivre au
maillage.

Cette description est un **complexe linéaire par morceaux** : la géométrie est
faite de points, de segments droits et de morceaux plans. Une surface CAO courbe
est représentée par ses triangles de surface ; le générateur ne dispose d'aucune
surface CAO sous-jacente sur laquelle projeter un nouveau nœud.

| Entrée | Signification |
|---|---|
| Nœuds | Coordonnées, un marqueur de point facultatif et une valeur positive facultative de taille de maillage |
| Triangles | La frontière extérieure et les interfaces internes, avec des marqueurs de surface |
| Arêtes | Segments prescrits, avec des marqueurs de ligne |
| Tétraèdres existants | Volumes sources et interfaces facultatifs pour la reconstruction |

Les marqueurs sont des identifiants entiers. Ils permettent à l'application de
rattacher les entités générées aux groupes de points, de lignes, de surfaces et
de volumes. La bibliothèque elle-même n'interprète pas un marqueur comme un
matériau, une condition aux limites ou une unité physique.

Une surface doit être **fermée et conforme**. Les triangles peuvent se
rencontrer en un sommet commun ou le long d'une arête commune complète. Un
croisement, un interstice ou un sommet situé à l'intérieur de l'arête d'un autre
triangle sans division correspondante ne constituent pas une frontière conforme.
Les contraintes de ligne explicites sur une surface exigent elles aussi une
connectivité de surface compatible. Une orientation cohérente de la surface est
recommandée.

Il faut distinguer les exigences d'entrée de la bibliothèque et le déroulement
dans l'application. Dans l'application, **Vérifier l'intégrité de la surface**
peut tenter de diviser les éléments qui se coupent avant d'appeler le
générateur. Ce prétraitement appartient à `range-model-lib` ; `RTetraMesher`
lui-même ne l'effectue pas.

### 1.2 Tétraèdres et mesures géométriques

Un tétraèdre linéaire a quatre positions de sommets `a`, `b`, `c` et `d`. On
définit

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Le générateur ordonne les sommets de sortie de sorte que `D > 0`. Un déterminant
nul signifie un tétraèdre plat ; un déterminant négatif signifie que l'ordre des
sommets est inversé. Les diagnostics numériques rejettent également les volumes
non finis.

Les six longueurs d'arête sont `l_ij = |x_j - x_i|`. Deux mesures de forme
utilisées par le générateur ne doivent pas être confondues :

| Mesure | Définition | Tétraèdre régulier |
|---|---|---|
| Rapport rayon/arête `q_R` | Rayon de la sphère circonscrite `R` divisé par l'arête la plus courte `l_min` | `sqrt(6)/4`, environ `0.6123724` |
| Rapport d'aspect `q_A` | Arête la plus longue `l_max` divisée par la plus petite hauteur `h_min` | `sqrt(3/2)`, environ `1.224745` |
| Angle dièdre minimal | Plus petit angle interne entre deux faces du tétraèdre | environ `70.52878 degrees` |

Le **rapport rayon/arête** commande le raffinement. Le **rapport d'aspect** est
une statistique affichée. Une limite rayon/arête de `1.6` ne signifie donc pas
une limite de rapport d'aspect de `1.6`.

Si `A_i` est l'aire de la face opposée au sommet `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Le centre de la sphère circonscrite `o = a + r` s'obtient par

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Pour des normales de faces orientées de manière cohérente `n_i` et `n_j`,
l'angle dièdre interne peut être évalué par

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

avec conversion en degrés. Cette forme conserve les petits angles de manière
plus fiable que la soustraction de valeurs presque égales dans un calcul d'arc
cosinus.

Un **élément effilé** (sliver) peut avoir des arêtes de longueurs comparables et
pourtant un volume presque nul. Les longueurs d'arête ou le rapport rayon/arête
seuls sont donc des contrôles de qualité insuffisants : examinez aussi les
angles dièdres et le nombre d'éléments presque plats.

### 1.3 Tétraédrisation de Delaunay initiale

`RDelaunayTetrahedralizer` part des points d'entrée. Il choisit un tétraèdre
initial non dégénéré et insère les points restants par une construction
incrémentale de **Bowyer-Watson** :

1. Localiser le nouveau point dans la tétraédrisation actuelle.
2. Trouver la cavité connexe des tétraèdres dont les sphères circonscrites le
   contiennent.
3. Supprimer ces tétraèdres.
4. Relier le nouveau point à la frontière triangulaire de la cavité.
5. Mettre à jour les informations de voisinage et de localisation des sommets.

Une tétraédrisation de Delaunay satisfait la condition de la sphère vide : la
sphère circonscrite ouverte d'un tétraèdre ne contient aucun autre point
d'entrée. C'est un arrangement de départ utile, mais il ne reproduit pas chaque
triangle de surface prescrit et ne garantit pas un bon angle dièdre minimal.

Avant l'insertion, les points sont ordonnés le long d'une courbe de remplissage
de l'espace, de sorte que les positions successives soient généralement proches.
Les coordonnées en double détectées à l'insertion sont associées à un sommet
actif existant. Il ne s'agit pas d'une soudure générale des nœuds proches ni
d'une réparation de surface. Les données de sortie directes peuvent conserver
des entrées en double inutilisées, car les positions des nœuds d'entrée dans la
liste des nœuds sont préservées.

L'extérieur de l'enveloppe convexe est représenté par des **tétraèdres
fantômes** ayant un sommet à l'infini. Ils fournissent un extérieur explicite
pour la localisation des points et la classification ultérieure des régions ;
ils ne sont jamais exportés comme éléments finis.

### 1.4 Prédicats robustes et tolérance géométrique

Deux prédicats commandent les décisions topologiques :

| Prédicat | Décision |
|---|---|
| `orient3d(a,b,c,d)` | De quel côté du plan passant par trois points se trouve le quatrième point |
| `inSphere(a,b,c,d,p)` | Si `p` est à l'intérieur, à l'extérieur ou sur la sphère circonscrite d'un tétraèdre orienté positivement |

`RGeometricPredicates` évalue d'abord une expression en virgule flottante avec
une borne d'erreur. Un signe incertain est réévalué à l'aide de développements
en virgule flottante. Les configurations exactement cosphériques sont résolues
par une perturbation symbolique déterministe fondée sur l'ordre des points, et
non par un déplacement physique des nœuds.

Ces prédicats protègent les décisions de signe. Les coordonnées, les centres des
sphères circonscrites, les positions de lissage et la plupart des valeurs de
qualité restent des grandeurs en virgule flottante. Des prédicats exacts ne
rendent pas exacte toute la géométrie construite et ne rendent pas récupérable
toute entrée contrainte.

La **tolérance de coplanarité** sans dimension a un rôle distinct. Des triangles
de surface voisins de même marqueur peuvent appartenir à une même facette
lorsque leurs normales satisfont le test angulaire

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

et que les triangles se trouvent de part et d'autre de leur arête commune. Le
maillage utilise aussi des tolérances d'orientation mises à l'échelle afin
d'éviter de créer des cellules numériquement plates près d'un plan. Cette option
n'est pas une distance absolue pour fusionner des surfaces proches quelconques
ou fermer des trous.

### 1.5 Récupération de la frontière et facettes planes

Des arêtes ou des triangles prescrits peuvent manquer dans le maillage de
Delaunay initial. La récupération de la frontière les intègre au maillage
tétraédrique.

La frontière de travail contient des **sous-segments** et des **sous-faces**. Un
sous-segment est une arête qui ne doit pas disparaître par basculement : une
ligne explicite, un bord de groupe de surfaces, une arête vive ou une autre
arête séparant des facettes. Une sous-face est un triangle de la triangulation
actuelle de la frontière.

Des triangles coplanaires voisins de même marqueur, non séparés par un
sous-segment, forment une **facette**. Le contour de la facette est prescrit ;
ses diagonales internes sont libres de changer. Une surface plane peut donc
avoir un arrangement de triangles différent après la génération, bien que sa
forme et son groupe de surfaces soient conservés.

Les sous-segments manquants sont traités avant les sous-faces manquantes. La
récupération peut :

- adopter une diagonale compatible ou une triangulation validée d'une zone plane
  déjà présente dans le maillage volumique ;
- diviser un segment contraint ;
- insérer un nœud sur une facette et remplacer sa triangulation de surface
  locale ;
- réessayer, au centre de gravité d'un triangle, un placement infructueux au
  centre de la sphère circonscrite.

Le remplacement d'une zone plane est vérifié avant d'être validé, y compris sa
frontière, ses arêtes contraintes, son ensemble de sommets, son aire, son
orientation et son marqueur de surface. Cela évite d'imposer un choix
particulier de diagonales planes par des subdivisions répétées.

Un point inséré remplace une cavité volumique dont la frontière est visible
depuis ce point. Les sous-faces de frontière récupérées bloquent les cavités,
sauf si elles sont elles-mêmes explicitement remplacées. C'est ainsi que le
raffinement évite de traverser une paroi ou une interface de matériaux déjà
récupérée.

La récupération comporte des garde-fous de longueur et de travail. L'échelle de
division minimale actuelle est fondée sur la diagonale de la boîte englobante du
modèle `L_model` :

```
l_split = 1e-8 * L_model
```

Un détail contraint peut atteindre cette limite par des divisions répétées, même
lorsque la surface d'origine a des triangles beaucoup plus grands. Un échec à
cette échelle est un échec de la récupération, et non la preuve que les
triangles d'entrée se coupent.

### 1.6 Suppression de l'extérieur et classification des régions

Après la récupération, les triangles agissent comme des barrières dans le graphe
d'adjacence des tétraèdres. La classification se propage d'abord à partir des
tétraèdres fantômes sans franchir ces barrières. Toutes les cellules finies
ainsi atteintes sont hors du domaine et sont exclues du maillage exporté.

Chaque ensemble connexe restant de tétraèdres devient une **région**. Cela
permet des solides séparés et des interfaces internes conformes entre matériaux.

Une coque intérieure fermée n'est pas automatiquement une cavité vide. Elle
sépare une autre région bornée, qui est également maillée. Un trou traversant
relié à l'extérieur est différent : son espace vide est accessible à la
propagation depuis l'extérieur. `RTetraMeshData` n'a pas d'entrée explicite de
germes de trou permettant de supprimer une région fermée quelconque. Vérifiez
les régions conservées lorsque vous modélisez des coques imbriquées.

### 1.7 Raffinement : taille, forme et empiètement

Lorsque **Maillage de qualité** est activé, `RTetraMeshRefiner` place les
cellules inacceptables dans une file de priorité. Les violations de taille sont
traitées avant les violations de forme.

Un tétraèdre peut être marqué pour raffinement lorsque l'un des critères actifs
n'est pas respecté :

```
V > V_max                          critère de volume maximal
R / l_min > q_max                  critère rayon/arête
theta_min,free < theta_requested    critère d'angle dièdre
R > 0.75 * h                       critère de la fonction de taille de maillage
```

`h` est la moyenne des valeurs positives de taille de maillage aux nœuds sommets
de la cellule. Les tailles des nouveaux nœuds sont interpolées à partir des
informations de maillage existantes. Lorsque le volume maximal et une fonction
de taille sont tous deux actifs, chacun peut marquer une cellule comme trop
grande.

La fonction de taille est une échelle locale souhaitée, et non la promesse que
chaque arête se situe entre les longueurs d'arête minimale et maximale saisies
dans l'interface. Le test réel de la cellule utilise le rayon de la sphère
circonscrite. À titre de référence, un tétraèdre régulier de longueur d'arête
`a` a

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Le raffinement propose le centre de la sphère circonscrite. Si l'atteindre ou
l'insérer empiétait sur une arête ou une face contrainte, la division de cet
élément de frontière est envisagée à la place. Les insertions sont également
soumises à des contrôles d'espacement minimal et de protection des détails. Une
réparation locale suit les insertions acceptées, et les mauvaises cellules
nouvellement créées sont remises dans la file.

Une paire de faces prescrites fixe l'angle dièdre entre elles. Lors du contrôle
de l'angle dièdre minimal demandé, le générateur sépare ces angles **contraints
par la géométrie** des angles libres. La subdivision ne peut pas supprimer un
angle imposé par la surface d'entrée sans modifier cette surface.

Le raffinement est borné par des nombres de passes, des limites de tentatives,
des longueurs minimales, des garde-fous d'espacement et des budgets de nœuds. Il
peut renvoyer un maillage valide qui manque encore des objectifs de qualité ou
de taille. Ce sont l'avertissement et les comptages finaux, et non la seule
réussite de l'exécution, qui indiquent si ces objectifs ont été atteints.

### 1.8 Optimisation locale bornée

`RTetraMeshOptimizer` effectue une réparation initiale après la classification.
Lorsque le maillage de qualité est activé, il effectue aussi une optimisation de
finition après le raffinement. Les réparations sont des opérations locales,
notamment des basculements de faces et d'arêtes, le déplacement de sommets
intérieurs ajoutés admissibles et des essais bornés de remplacement de zones ou
de placement de points pour les cellules difficiles.

L'optimiseur vérifie, pour les remplacements proposés, le volume positif, la
connectivité, la cohérence des régions, les faces et arêtes prescrites et
l'acceptation de la qualité. Les sommets de frontière ne sont pas lissés hors de
leur surface. Les sommets d'entrée d'origine ne sont pas admissibles aux
opérations de déplacement des sommets intérieurs ajoutés.

L'évaluation de la qualité comprend le rapport moyen

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 sur les six arêtes )
```

qui vaut `1` pour un tétraèdre régulier et tend vers `0` lorsque la cellule
s'aplatit. Il est considéré avec les mesures rayon/arête et d'angles dièdres,
selon des règles d'acceptation propres à chaque étape.

Aucun optimum global ni arrêt à la qualité parfaite n'est revendiqué. Les
balayages ordonnés, les visites de zones et les essais de placement ont des
budgets finis. Un message signalant qu'un budget de file est atteint décrit une
limite de travail ; il n'équivaut ni à un élément invalide ni à un échec de la
récupération de la frontière.

### 1.9 Sortie linéaire et quadratique

Le maillage géométrique est généré avec des tétraèdres à quatre nœuds. Pour la
sortie **Quadratique (second ordre)**, un nœud est ensuite ajouté au milieu de
chaque arête unique, partagé par les éléments incidents à cette arête :

| Entité | Linéaire | Quadratique |
|---|---|---|
| Arête | 2 nœuds sommets | 2 nœuds sommets et 1 nœud milieu d'arête |
| Triangle | 3 nœuds sommets | 3 nœuds sommets et 3 nœuds milieux d'arête |
| Tétraèdre | 4 nœuds sommets | 4 nœuds sommets et 6 nœuds milieux d'arête |

Pour les coordonnées barycentriques du tétraèdre `L_0` à `L_3`, les fonctions de
forme quadratiques usuelles associées à ces nœuds sont

```
N_i  = L_i * (2 * L_i - 1)     sommet i
N_ij = 4 * L_i * L_j           arête i-j
```

Les nœuds milieux restent sur des arêtes droites. Choisir le second ordre ne
projette pas une frontière à facettes sur une surface CAO courbe, n'améliore pas
la forme des cellules linéaires sous-jacentes et n'effectue pas une autre passe
de raffinement. Les statistiques de qualité utilisent la géométrie des nœuds
sommets ; les nœuds milieux ajoutés sont comptés séparément.

La sortie quadratique ne signifie pas non plus que chaque solveur physique prend
en charge ces types d'éléments. Consultez le manuel du problème concerné avant
de choisir l'ordre pour une analyse.

### 1.10 Reconstruction et transfert des résultats

**Reconstruire le maillage (réutiliser les nœuds actuels)** fournit les
tétraèdres existants comme information supplémentaire sur les régions et leurs
interfaces. Les faces séparant des marqueurs de volumes sources différents sont
récupérées même si le modèle n'y a pas de triangles de surface explicites.

La reconstruction commence néanmoins par une nouvelle tétraédrisation des nœuds
sommets d'entrée. Elle ne conserve ni chaque ancien élément, ni chaque ancienne
face, ni les anciens numéros d'éléments. Les régions de sortie sont associées
aux marqueurs des volumes sources par échantillonnage des tétraèdres sources.
Vérifiez les affectations de régions et de matériaux après un remaillage
complexe.

Au niveau de l'application, une entrée du second ordre est réduite à la
géométrie des nœuds sommets avant la génération. De nouveaux nœuds milieux sont
créés si une sortie du second ordre est demandée. Les appelants directs de la
bibliothèque doivent gérer eux-mêmes la conversion d'entrée correspondante.

**Conserver les résultats calculés** est assuré par `RMeshResultsInterpolator`
dans `range-model-lib`. Les variables nodales sont transférées par interpolation
sur les éléments ; les variables d'élément reprennent les valeurs des éléments
sources localisés du type approprié. Les informations de l'élément le plus
proche peuvent être utilisées lorsque la nouvelle position se trouve hors de
l'ancien maillage.

Ce transfert n'est pas une nouvelle solution ni une projection conservative de
la masse, de l'énergie ou des forces. Vérifiez les bilans et résolvez de nouveau
avant d'accepter les résultats remaillés.

---

## 2. Interface graphique

Ouvrez `Géométrie` -> `Volume` -> `Générer un maillage tétraédrique` pour
afficher **Générer un maillage 3D**. La description plus courte de l'action se
trouve dans [Générer un maillage
tétraédrique](../../actions/fr/action_geometry-volume_generate_tetrahedra.md).

Ni matériau ni type de problème n'est nécessaire pour générer la géométrie. Ils
sont nécessaires plus tard pour l'analyse qui l'utilise.

### 2.1 Ordre et contrôles de la géométrie

| Réglage | Signification pour le générateur Range |
|---|---|
| Ordre des éléments | Sortie linéaire ou quadratique ; l'ordre d'un maillage volumique existant est présélectionné |
| Vérifier l'intégrité de la surface | Tente de diviser les intersections avant la génération ; activé par défaut pour un modèle sans volumes |
| Reconstruire le maillage (réutiliser les nœuds actuels) | Utilise les régions tétraédriques et interfaces existantes ; disponible lorsque des volumes existent déjà |
| Conserver les résultats calculés | Interpole les variables existantes sur le nouveau maillage ; disponible lorsque des variables existent |

L'application maille une copie de travail. Le modèle généré est remis dans la
session après une génération et une consolidation réussies. La version du modèle
antérieure à la génération est enregistrée par la tâche de maillage de
l'application.

Le traitement de l'intégrité de la surface ne remplace pas l'inspection de la
géométrie. Une surface sans intersection peut encore présenter un interstice, un
nœud suspendu, des interfaces incompatibles ou des détails que la récupération
ne peut pas résoudre.

### 2.2 Réglages de qualité

| Réglage | Signification |
|---|---|
| Maillage de qualité | Active le raffinement de taille/qualité et l'optimisation finale ; la récupération de la frontière et la réparation initiale ont lieu même lorsqu'il est désactivé |
| Volume maximal des éléments | Volume supérieur demandé, positif ; `0` désactive ce critère particulier |
| Générer une fonction de taille de maillage | Construit une échelle souhaitée variable dans l'espace à partir d'une variable de résultat existante |
| Variable source | Le résultat dont le gradient spatial pilote le champ de taille, y compris les changements de direction des résultats vectoriels |
| Longueur d'arête minimale | Valeur souhaitée inférieure du champ de taille, affectée aux endroits à forte variation |
| Longueur d'arête maximale | Valeur souhaitée supérieure du champ de taille, affectée aux endroits à faible variation |

Les réglages du champ de taille exigent une variable existante et ne sont
utilisés que si **Maillage de qualité** et **Générer une fonction de taille de
maillage** sont tous deux activés. La fonction de taille n'est pas générée par
la simple réouverture de la boîte de dialogue : c'est une option explicite.
Choisissez des longueurs positives, le minimum ne dépassant pas le maximum. Le
champ de taille suit la **variation par unité de distance**, et non la valeur ou
la norme du résultat sélectionné. Pour chaque élément, l'indicateur est la plus
grande variation directionnelle entre paires de nœuds

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

où le numérateur est la norme euclidienne des différences de composantes pour
les résultats vectoriels. Un champ de vitesse qui change de direction peut donc
demander un raffinement même à vitesse constante en norme. Les résultats
d'élément sont d'abord interpolés aux nœuds. Chaque nœud reçoit le plus grand
indicateur de ses éléments incidents.

Les gradients nuls et ceux qui ne dépassent pas `0.001` fois le gradient le plus
fort utilisent **Longueur d'arête maximale**. Les différences de l'ordre de
l'arrondi en virgule flottante sont ignorées. Des gradients plus forts réduisent
la taille demandée vers **Longueur d'arête minimale** ; la boîte de dialogue
sature à la moitié du gradient le plus fort. La comparaison est relative au sein
du champ sélectionné, et non un seuil absolu en unités de température, de
pression ou d'une autre variable. Un gradient uniforme non nul demande une
taille uniforme. Un champ constant demande partout la plus grande taille.

Le champ de taille ne supprime pas les nœuds existants et ne désactive pas les
autres critères de raffinement. Pour éviter qu'une petite limite globale de
volume n'impose un raffinement dans les régions plates, réglez **Volume maximal
des éléments** sur `0`, ou choisissez une limite suffisamment grossière, et
réglez **Longueur d'arête maximale** sur l'échelle grossière souhaitée. Les
contraintes de qualité des éléments et la récupération de la frontière peuvent
encore exiger un raffinement local.

Les valeurs par défaut actuelles de l'application comprennent une limite
rayon/arête de `1.6`, un volume maximal de `0.1 m^3`, des éléments linéaires et
le maillage de qualité activé. L'application transmet au générateur Range un
objectif d'angle dièdre minimal de **10 degrés**. Le rapport rayon/arête,
l'objectif d'angle dièdre, la tolérance et le budget de nœuds de la bibliothèque
n'ont pas de réglages distincts dans cette boîte de dialogue. La section 6
distingue les valeurs par défaut directes de la bibliothèque des réglages de
l'application.

### 2.3 Unités et échelle du modèle

L'application indique le volume en `m^3` et les longueurs du champ de taille en
`m`. Assurez-vous que les coordonnées importées utilisent l'échelle voulue avant
de fixer l'une ou l'autre valeur. Un modèle importé mille fois trop grand a des
volumes un milliard de fois trop grands.

La bibliothèque seule n'attribue aucun système d'unités. Si ses coordonnées
utilisent une unité de longueur `U`, les tailles de maillage utilisent `U` et
les limites de volume `U^3`. Les angles sont en degrés et les rapports de forme
sont sans dimension.

Pour un raffinement tridimensionnel approximativement uniforme, diviser par deux
l'échelle de longueur peut exiger environ huit fois plus de cellules. Les
détails de la frontière, les réparations de qualité et les contraintes peuvent
modifier sensiblement cette estimation.

---

## 3. Tutoriel - mailler un cube unité

Cet exemple sépare les contrôles de maillage de toute solution physique.
Utilisez un cube uniquement surfacique s'étendant de `(0,0,0)` à `(1,1,1)` en
mètres, avec six faces fermées. Une version triangulée a huit sommets et douze
triangles. La section 6.2 fournit un exemple complet d'utilisation de la
bibliothèque pour exactement cette géométrie.

Les contrôles analytiques sont

```
Volume du domaine = 1 m^3
Aire extérieure   = 6 m^2
```

### Étape 1 - inspecter la surface

Créez ou importez le cube fermé, confirmez ses dimensions et recherchez les
arêtes ouvertes, les faces en double et les incohérences de connectivité. Une
surface qui semble seulement fermée à l'affichage peut encore contenir des nœuds
distincts à la même position apparente.

Enregistrez le modèle avant de modifier son maillage. Conservez les groupes de
surfaces si des faces distinctes doivent recevoir plus tard des conditions aux
limites différentes.

### Étape 2 - choisir le générateur et une taille modérée

Ouvrez **Générer un maillage 3D** et réglez :

| Réglage | Valeur |
|---|---|
| Générateur de maillage | Range |
| Ordre des éléments | Linéaire (premier ordre) |
| Vérifier l'intégrité de la surface | Activé |
| Reconstruire le maillage (réutiliser les nœuds actuels) | Désactivé pour ce modèle uniquement surfacique |
| Conserver les résultats calculés | Désactivé ; l'exemple n'a pas de variables de solution |
| Maillage de qualité | Activé |
| Volume maximal des éléments | `0.01 m^3` |
| Générer une fonction de taille de maillage | Désactivé |

Cliquez sur **OK**. Le générateur récupère la surface, classe la région
enfermée, raffine les cellules et optimise le maillage.

### Étape 3 - lire le résultat avant de résoudre

Vérifiez qu'un seul volume a été créé et qu'aucun élément invalide n'a été
signalé. La somme des volumes des tétraèdres doit être `1 m^3` et l'aire
extérieure doit rester `6 m^2`, à la précision numérique près.

Si chaque élément satisfait `V <= 0.01 m^3`, il faut au moins 100 tétraèdres
pour remplir ce cube. C'est une borne inférieure, et non une prédiction du
nombre exact de cellules : les critères de forme peuvent exiger davantage de
cellules, et un avertissement peut signaler un objectif de taille non atteint.

Examinez les plages de qualité, les histogrammes et les compteurs
d'avertissement. Le message indiquant que la génération s'est terminée avec
succès ne remplace pas le contrôle de ces valeurs.

### Étape 4 - raffiner et comparer

Recommencez avec `Volume maximal des éléments = 0.00125 m^3`, en conservant une
copie du premier maillage. L'objectif de volume est ainsi divisé par huit et
l'échelle de longueur du tétraèdre régulier à peu près divisée par deux.

Les deux maillages doivent représenter le même cube et conserver ses groupes de
surfaces. Leurs nombres de nœuds, leurs nombres d'éléments et leurs diagonales
internes n'ont pas à être dans un rapport fixe. Lorsqu'un problème physique est
affecté, comparez aussi un résultat approprié sur les deux maillages ; la
validité géométrique seule n'établit pas la convergence de la solution.

### Étape 5 - comparer la sortie quadratique

Générez de nouveau le premier maillage avec **Quadratique (second ordre)**
sélectionné. À réglages de génération par ailleurs identiques, la conversion
finale ajoute des nœuds milieux partagés à la topologie linéaire. Elle
n'améliore pas les mesures de qualité des nœuds sommets. Examinez le nombre
distinct de nœuds milieux et vérifiez que le solveur physique choisi accepte les
éléments quadratiques avant de le lancer.

---

## 4. Vérifier un maillage

### 4.1 Géométrie, topologie et groupes

Vérifiez les points suivants avant de vous fier à un maillage généré :

- Les régions attendues existent ; aucune région enfermée n'a été prise à tort
  pour un vide.
- Les interfaces internes séparent les groupes de volumes voulus.
- L'aire de la surface extérieure et le volume total enfermé concordent avec le
  modèle voulu.
- Les marqueurs de surface, de ligne et de point correspondent toujours aux
  groupes et conditions voulus de l'application.
- Le nombre d'éléments invalides est nul et chaque tétraèdre exporté a un volume
  signé positif.

Dans un maillage fermé, une face triangulaire extérieure appartient à un seul
tétraèdre. Une face interne ordinaire appartient à deux tétraèdres. Avec `T`
tétraèdres et `F_ext` faces extérieures, le nombre de faces triangulaires
uniques satisfait

```
F = (4 * T + F_ext) / 2
```

pour un maillage tétraédrique conforme de type variété (manifold). Les triangles
des interfaces internes entre matériaux sont également partagés par deux
tétraèdres ; ce ne sont pas des faces extérieures.

### 4.2 Statistiques et populations des histogrammes

La génération détaillée affiche des tableaux alignés dans le style de Range avec
les comptages d'entrée et de sortie, les minima/maxima de qualité et des
histogrammes.

| Tableau ou champ | Interprétation |
|---|---|
| Nœuds d'entrée et triangles de surface | Les données fournies au générateur, avant l'ajout de nœuds |
| Arêtes contraintes d'entrée | Segments explicites et déduits de la géométrie après l'initialisation de la frontière ; pas seulement les éléments ligne dessinés à l'origine |
| Germes de trou | Zéro, car le type d'entrée n'a pas de liste explicite de germes de trou |
| Nœuds générés | Nœuds sommets et, pour la sortie quadratique, les nœuds milieux supplémentaires |
| Faces de la frontière extérieure | Faces incidentes à un seul tétraèdre exporté |
| Faces sur les facettes d'entrée | Triangles de frontière et d'interface récupérés |
| Nœuds ajoutés sur les facettes/segments/à l'intérieur | Où des nœuds de Steiner ont été insérés |
| Nœuds milieux d'arête | Nœuds ajoutés par la conversion quadratique finale, distincts du raffinement |
| Angles d'entrée minimaux | Angles dans les triangles d'entrée d'origine et entre facettes d'entrée incidentes, et non angles des cellules de sortie |

L'histogramme du rapport d'aspect compte **un échantillon par tétraèdre
valide**. Les histogrammes des angles de faces comptent **douze échantillons par
tétraèdre valide**, trois pour chacune de ses quatre faces. Les histogrammes des
angles dièdres comptent **six échantillons par tétraèdre valide**. Une face
interne contribue par ses deux cellules incidentes ; l'histogramme des angles de
faces n'est pas un histogramme des triangles de frontière uniques.

Les classes des histogrammes sont :

- Rapport d'aspect : seuils `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`, puis la
  classe supérieure non bornée. Un seuil exact est compté dans la classe
  inférieure.
- Angles de faces : classes de dix degrés de `0` à `180 degrees`.
- Angles dièdres : `0-5`, `5-10`, classes de dix degrés jusqu'à `70-80`,
  `80-110`, classes de dix degrés jusqu'à `160-170`, puis `170-175` et
  `175-180 degrees`.

Les cellules invalides sont comptées séparément et exclues du calcul des plages
et des histogrammes. Un faible comptage dans l'histogramme ne doit pas masquer
un nombre non nul d'éléments invalides.

### 4.3 Avertissements de qualité

Le récapitulatif final des contraintes est plus précis qu'un seul angle minimal
:

| Compteur | Signification |
|---|---|
| Rayon/arête | Cellules dépassant l'objectif rayon/arête actif |
| Dièdre | Cellules ayant un angle inférieur à l'objectif qui ne se trouve pas entre deux faces prescrites |
| Volume/taille | Cellules ne respectant pas le critère actif de volume ou de rayon circonscrit/fonction de taille |
| Presque plates | Cellules avec `6*V/l_max^3 < 1e-12` |
| Invalides | Cellules à connectivité invalide, à volume non positif ou non fini |
| Angles contraints par la géométrie | Cellules ayant un angle inférieur à l'objectif entre des faces prescrites |

La valeur `p95` rayon/arête est le 95e centile empirique des valeurs rayon/arête
des cellules. Ce n'est pas un centile du rapport d'aspect. Examinez à la fois la
distribution et ses pires cellules ; un bon centile peut coexister avec quelques
très mauvais éléments.

Le rapport des angles inférieurs à un degré distingue les paires de faces
internes/libres et les paires de faces prescrites. Une cellule peut figurer dans
les deux catégories ; ces comptages ne doivent donc pas être simplement
additionnés comme des ensembles disjoints.

L'**avertissement sur les éléments effilés** de l'application est un autre
contrôle, distinct, fondé sur les rapports de distances entre nœuds. Il peut
signaler des éléments de surface comme de volume. Il n'est pas identique au test
d'angle dièdre minimal ou d'élément presque plat du générateur.

### 4.4 Progression, profilage et export de diagnostic

Les libellés de progression distinguent la préparation, la récupération de la
frontière, le raffinement, la réparation, l'optimisation, la conversion
quadratique et les diagnostics. Les pourcentages décrivent la liste de travail
actuellement mesurée, et non une part du temps total ou une estimation du temps
restant. Le travail adaptatif peut croître lorsqu'une division crée davantage de
cellules.

Le journal indique aussi les durées des phases et des compteurs de travail tels
que les évaluations de qualité, les succès de cache, les recherches autour des
sommets, les visites de zones et les budgets atteints. Ils aident à déterminer
si une longue exécution passe son temps à récupérer la géométrie, à ajouter des
nœuds ou à tenter des réparations locales de qualité.

Les appelants directs de la bibliothèque peuvent définir `qualityReportPath`
pour demander un rapport de diagnostic JSON. Il comprend le récapitulatif de
qualité et jusqu'à 50 des pires cellules, leurs voisines, leurs contraintes et
des informations sur les tentatives de réparation. Cette option n'a pas de
réglage distinct dans la boîte de dialogue **Générer un maillage 3D**.

### 4.5 Convergence en maillage d'un résultat physique

Un maillage géométriquement valide est nécessaire, mais il ne garantit pas une
solution par éléments finis précise. Refaites une analyse sur un maillage plus
fin et comparez la grandeur qui importe : un déplacement, un flux de chaleur,
une perte de pression, une force de réaction ou une autre grandeur pertinente.

Une fonction de taille pilotée par un résultat utilise les différences d'une
variable existante pour demander plus de détail. Ce n'est pas un estimateur
d'erreur certifié. Réinterpoler d'anciens résultats sur un maillage plus fin
sans résoudre de nouveau ne constitue pas une étude de convergence.

---

## 5. Limitations et dépannage

### 5.1 Limitations géométriques et numériques

- **Géométrie plane par morceaux uniquement.** Le raffinement de surface suit la
  triangulation fournie. La courbure CAO n'est pas retrouvée à partir d'un
  fichier STL ni par l'insertion de nœuds milieux.
- **Une entrée conforme est requise.** La bibliothèque n'effectue pas de
  réparation CAO quelconque, d'unions booléennes, de fermeture d'interstices ni
  de réparation d'intersections. Le prétraitement de l'application est une
  tentative distincte et bornée d'améliorer l'entrée.
- **Pas de germes de trou explicites.** Chaque région bornée restant après la
  classification de l'extérieur est maillée. Des coques imbriquées ne demandent
  pas à elles seules une cavité fermée vide.
- **Pas de garantie universelle de qualité.** Des angles aigus, des détails
  étroits et des contraintes protégées peuvent empêcher d'atteindre les
  objectifs demandés de rayon/arête, d'angle ou de taille.
- **Travail borné.** Les limites de nœuds, de passes, d'espacement et de zones
  empêchent une réparation sans fin ; elles peuvent laisser des violations de
  qualité ou terminer la récupération de la frontière par une erreur.
- **Maillages volumiques tétraédriques.** Le générateur ne crée pas de grilles
  hexaédriques, de couches limites prismatiques, de maillages de Delaunay
  pondérés ni de maillage à champ de taille anisotrope directionnel.
- **La reconstruction modifie la connectivité.** Elle conserve la géométrie des
  nœuds sommets d'entrée et utilise les anciennes régions, mais ne promet pas de
  préserver les anciens numéros d'éléments ni chaque ancienne diagonale.
- **Le transfert des résultats doit être vérifié.** L'interpolation n'est ni une
  projection conservative ni une résolution d'équilibre.

### 5.2 Interpréter les résultats courants

| Résultat | Contrôle ou action suivante |
|---|---|
| Les triangles n'enferment aucun volume | Rechercher les interstices, les jonctions non reliées et les faces manquantes ; une coque visuellement fermée peut être topologiquement ouverte |
| Une arête ou un triangle de frontière ne peut pas être divisé | Lire la raison du rejet, les identifiants des nœuds, les coordonnées précises et l'échelle de division minimale ; examiner le détail local avant de modifier les tolérances |
| Aucune intersection de triangles trouvée, mais la récupération échoue | Vérifier la conformité, l'échelle des détails et les limites numériques de la récupération ; le contrôle des intersections n'est pas un test complet de maillabilité |
| Les garde-fous du raffinement ont rejeté des insertions | Examiner les détails étroits et les angles contraints ; forcer davantage d'insertions n'est pas automatiquement un remède valable |
| Budget de file ou de nœuds atteint | Examiner quels objectifs restent non atteints et si davantage de travail ou une modification de la géométrie se justifie |
| Région supplémentaire inattendue dans une coque | Vérifier la distinction entre une région de matériau enfermée et un vide souhaité |
| Davantage de nœuds après avoir changé uniquement l'ordre des éléments | Vérifier le nombre de nœuds milieux ; la conversion quadratique ajoute des nœuds d'interpolation sans autre passe de raffinement linéaire |
| Les résultats remaillés changent après une nouvelle résolution | Comparer séparément l'erreur d'interpolation, l'erreur de discrétisation et la convergence de la résolution physique |

N'augmentez pas aveuglément la tolérance de coplanarité pour faire passer un cas
en échec. Elle modifie les classifications géométriques et peut effacer des
distinctions dont le modèle a besoin. De même, abaisser seulement l'échelle de
division minimale peut prolonger des subdivisions répétées sans récupérer la
contrainte manquante.

---

## 6. Interface de la bibliothèque

### 6.1 Classes, valeurs par défaut et portée des options

`range-element-lib` dépend de `range-base-lib` et de Qt, et travaille sur des
données de maillage simples. Elle ne dépend ni de `RModel` ni de la session de
l'application. La conversion depuis et vers un modèle de l'application
appartient à `RModelTetraMesh` dans `range-model-lib`.

| Classe | Responsabilité |
|---|---|
| `RTetraMesher` | Chaîne de génération complète |
| `RTetraMeshData` | Nœuds, arêtes, triangles, tétraèdres, marqueurs et voisins |
| `RTetraMeshOptions` | Réglages de génération, de raffinement et de rapport |
| `RGeometricPredicates` | Signes robustes d'orientation et d'appartenance à la sphère |
| `RDelaunayTetrahedralizer` | Tétraédrisation initiale des points |
| `RTetraMesh` | Localisation des points, cavités, connectivité et remplacements locaux |
| `RBoundaryRecovery` | Segments/facettes prescrits et classification des régions |
| `RTetraMeshRefiner` | Raffinement de taille/forme et garde-fous d'insertion |
| `RTetraMeshOptimizer` | Réparation bornée et amélioration de la qualité |
| `RTetraMeshQuality` | Évaluation de la qualité et diagnostics des contraintes |
| `RTetraMeshStatistics` | Comptages, plages et histogrammes pour le rapport détaillé |

Ce sont les **valeurs par défaut directes de la bibliothèque**, et non une copie
de tous les réglages de l'application :

| Méthode de `RTetraMeshOptions` | Valeur par défaut | Signification |
|---|---|---|
| `setVerbose(bool)` | `false` | Statistiques détaillées et sortie de profilage |
| `setReconstruct(bool)` | `false` | Utiliser les tétraèdres sources pour les régions/interfaces |
| `setQualityMesh(bool)` | `true` | Raffinement et optimisation finale |
| `setRadiusEdgeRatio(double)` | `2.0` | `R/l_min` maximal demandé ; une valeur non positive désactive ce test de raffinement |
| `setMinDihedralAngle(double)` | `0 degrees` | Objectif explicite d'angle minimal pour le raffinement ; les valeurs positives l'activent |
| `setVolumeConstraint(double)` | `0` | Objectif de volume maximal ; les valeurs positives l'activent |
| `setUseSizeFunction(bool)` | `false` | Utiliser les tailles positives fournies aux nœuds d'entrée |
| `setTolerance(double)` | `1e-8` | Tolérance relative de coplanarité |
| `setMaxSteinerNodes(unsigned int)` | `0` | Utiliser le budget interne par défaut, actuellement 5 000 000 nœuds ajoutés |
| `setElementOrder(int)` | `1` | Sortie linéaire ; `2` demande la conversion avec nœuds milieux |
| `setQualityReportPath(string)` | vide | Fichier de diagnostic JSON facultatif |

Les limites de nœuds contrôlent le travail, et non le nombre final exact de
nœuds. Une division de frontière peut exiger plus d'une insertion avant qu'une
limite de raffinement ne soit de nouveau vérifiée ; la récupération et
l'optimisation ont aussi leurs propres règles de travail borné. Les nœuds
milieux quadratiques sont ajoutés ensuite et ne font pas partie du budget de
raffinement de Steiner. La récupération initiale de la frontière a son propre
garde-fou, actuellement le plus petit du budget de nœuds et de
`100*N_input + 100000` nœuds ajoutés.

### 6.2 Exemple - générer et vérifier le cube unité

L'exemple C++ suivant utilise les mêmes réglages que le premier maillage du
tutoriel. Les en-têtes et les dépendances d'édition de liens sont fournis par la
cible CMake `range-element-lib`. Une application plus importante devrait aussi
traiter `RError` en cas d'échec de la génération.

```cpp
#include <cmath>
#include <iostream>
#include <rel_tetra_mesher.h>

int main()
{
    RTetraMeshData input, output;
    const double nodes[8][3] = {
        {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
        {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
    };
    const int triangles[12][3] = {
        {0,2,1}, {0,3,2}, {4,5,6}, {4,6,7},
        {0,1,5}, {0,5,4}, {1,2,6}, {1,6,5},
        {2,3,7}, {2,7,6}, {3,0,4}, {3,4,7}
    };
    for (const auto &node : nodes)
    {
        input.addNode(node[0], node[1], node[2]);
    }
    for (const auto &triangle : triangles)
    {
        input.addTriangle(triangle[0], triangle[1], triangle[2], 0);
    }

    RTetraMeshOptions options;
    options.setVerbose(true);
    options.setQualityMesh(true);
    options.setRadiusEdgeRatio(1.6);
    options.setMinDihedralAngle(10.0);
    options.setVolumeConstraint(0.01);
    options.setTolerance(1e-10);
    options.setElementOrder(1);
    RTetraMesher::generate(input, options, output);

    double totalVolume = 0.0;
    for (size_t i = 0; i < output.getTetrahedra().size(); i++)
    {
        const double volume = output.findTetrahedronVolume(int(i));
        if (!(volume > 0.0) || !std::isfinite(volume))
        {
            return 1;
        }
        totalVolume += volume;
    }
    std::cout << "Tetrahedra: " << output.getTetrahedra().size()
              << ", total volume: " << totalVolume << '\n';
    return std::fabs(totalVolume - 1.0) < 1e-10 ? 0 : 1;
}
```

Les tétraèdres exportés portent des marqueurs de région et des indices de
voisins. Un voisin absent vaut `RTetraMeshData::noTetrahedron`. Examinez les
marqueurs de région générés plutôt que de compter sur un ordre particulier des
cellules ou un nombre exact de tétraèdres.

Pour les données quadratiques, la connectivité des sommets reste dans `nodeIDs`
; les indices supplémentaires se trouvent dans `midNodeIDs`, ou `midNodeID` pour
une arête. L'ordre des arêtes du tétraèdre est `0-1, 1-2, 2-0, 0-3, 1-3, 2-3` ;
celui du triangle est `0-1, 1-2, 2-0`. Les nœuds milieux suivent les nœuds
d'entrée et de Steiner dans la liste des nœuds de sortie.

Un appelant direct qui reconstruit des données quadratiques doit d'abord fournir
une description linéaire appropriée avec les nœuds sommets. L'enveloppe de
l'application effectue cette conversion ; transmettre chaque nœud milieu comme
un nouveau sommet indépendant constitue une entrée de maillage différente.
