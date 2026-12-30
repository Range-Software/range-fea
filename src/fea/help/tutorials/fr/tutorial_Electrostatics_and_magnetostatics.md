# Électrostatique et magnétostatique

Ce tutoriel présente le déroulement complet d'une analyse **Electro-statics** (électrostatique) et **Magneto-statics** (magnétostatique), du modèle vide au rapport : une barre de cuivre est soumise à une faible tension, le courant qui la traverse est calculé, puis le champ magnétique de ce courant est évalué.

Les deux types de problème fonctionnent toujours par paire. **Electro-statics** calcule le potentiel électrique, le champ électrique, la densité de courant et la chaleur Joule. **Magneto-statics** reprend la densité de courant et évalue, avec la loi de Biot-Savart, le champ magnétique qu'elle produit. L'ordre est important : la tâche d'électrostatique est donc toujours résolue en premier.

Les étapes sont :

1. Créer une géométrie
2. Configurer un problème
3. Résoudre le problème
4. Exploiter les résultats
5. Créer un rapport

La barre mesure `0,1` `[m]` de long et sa section carrée `0,01` `[m]` sur `0,01` `[m]`. Ces dimensions rendent faciles à suivre les calculs manuels présentés à la fin de la configuration.

_Remarque : les champs numériques utilisent le séparateur décimal de votre système, par exemple `0,01` au lieu de `0.01` sur un système à virgule décimale. Les captures d'écran de ce tutoriel ont été réalisées sur un tel système._

## 1. Créer une géométrie

### 1.1 Créer un nouveau modèle

**Menu :** _Fichier -> Nouveau modèle_

Saisissez **Bar** comme nom du modèle (la description est facultative) et cliquez sur **OK**.

![Nouveau modèle](image-EM-New_model.png)

Comme aucun problème n'est affecté au modèle qui vient d'être créé, la boîte de dialogue **Sélectionner le problème** s'ouvre. Cliquez sur **Ignorer pour le moment** ; le problème sera sélectionné à l'[étape 2](#2-configurer-un-problème), une fois la géométrie prête.

### 1.2 Dessiner la barre

**Menu :** _Géométrie -> Dessiner -> Dessiner un hexaèdre_

Le panneau **Dessiner un objet** s'affiche à droite de la fenêtre principale. Réglez les valeurs de sorte que la barre soit orientée selon l'axe X :

| Propriété | Valeur |
|---|---|
| Position | 0;0;0 |
| Taille X | 0,1 |
| Taille Y | 0,01 |
| Taille Z | 0,01 |
| Divisions X | 10 |
| Divisions Y | 1 |
| Divisions Z | 1 |

Pour modifier une valeur, double-cliquez dessus, saisissez la nouvelle et appuyez sur _Entrée_. Laissez **Fusionner les nœuds proches** coché, cliquez sur **OK**, puis répondez **Oui** à la question **Dessiner les objets ?**.

![Dessiner un hexaèdre](image-EM-Draw_hexahedron.png)

La barre est ajoutée au modèle sous la forme d'une seule entité **surfacique** composée d'éléments quadrilatères. Ses dimensions sont affichées dans la zone 3D.

### 1.3 Marquer les faces

Les conditions aux limites ne peuvent être affectées qu'à des entités et, pour l'instant, toutes les faces de la barre appartiennent à la même entité **surfacique**. Divisez-la en surfaces logiques par **marquage** :

**Menu :** _Géométrie -> Surface -> Marquer la surface_

Rien n'est sélectionné, l'option **Marquer automatiquement toutes les entités** est donc présélectionnée. Conservez l'**Angle de séparation** de `45` et cliquez sur **Ok**. Les faces sont regroupées selon leur angle, ce qui donne une entité pour chacune des six faces de la barre.

![Marquer la surface](image-EM-Mark_surface_dialog.png)

Développez le groupe **Surfaces** dans l'**arbre du modèle**. Les quatre longues faces (**Surface 1** à **Surface 4**) sont composées de dix éléments chacune, les deux faces d'extrémité (**Surface 5** et **Surface 6**) d'un seul élément. Ce sont ces deux dernières qui porteront le potentiel électrique ; renommez-les en double-cliquant sur leur nom dans l'**arbre du modèle** :

- **Surface 6**, la face en `x = 0`, en **Ground**
- **Surface 5**, la face en `x = 0.1`, en **Supply**

_Remarque : si vous n'êtes pas sûr de la face concernée, sélectionnez une entité dans l'**arbre du modèle** pour la mettre en évidence dans la zone 3D. Le choix de l'une ou de l'autre est sans importance pour le résultat ; seul le signe du sens du courant en dépend._

### 1.4 Générer le maillage volumique

Les deux types de problème sont résolus sur un maillage volumique.

**Menu :** _Géométrie -> Volume -> Générer un maillage tétraédrique_

Les valeurs préremplies de la boîte de dialogue **Générer un maillage 3D** (le générateur de maillage **Range**, des éléments **linéaires** et un **Volume maximal des éléments** de `1e-08` `[m^3]`) conviennent. Cliquez sur **OK**.

![Générer un maillage 3D](image-EM-Generate_mesh_dialog.png)

À la fin du maillage, un nouveau groupe **Volumes** contenant **Volume 1** apparaît dans l'**arbre du modèle**. Avec les valeurs préremplies, le volume se compose de 1693 tétraèdres et de 517 nœuds. Le message sur les éléments presque plats dans l'onglet **Sortie de l'application** est un avertissement de qualité du générateur de maillage ; il peut être ignoré pour cette barre simple.

### 1.5 Enregistrer le modèle

**Menu :** _Fichier -> Enregistrer le modèle_

La boîte de dialogue **Enregistrer le modèle** propose le nom de fichier **Bar.json** et le dossier **data**. Cliquez sur **Enregistrer** pour accepter.

## 2. Configurer un problème

### 2.1 Sélectionner les types de problème

**Menu :** _Problème -> Sélectionner le problème_ (ou le bouton **Sélectionner le problème** de la barre d'outils ou du panneau de droite)

Cliquez sur la tuile **Magneto-statics**. La tuile **Electro-statics** est cochée automatiquement et marquée **Requis**, car le champ magnétique est calculé à partir de la densité de courant que seule la tâche d'électrostatique produit. L'**Ordre de résolution** affiché sous les tuiles est **Electro-statics -> Magneto-statics**. **Modal analysis** est marqué **Incompatible**. Cliquez sur **OK**.

![Sélectionner le problème](image-EM-Select_problem.png)

Aucun des deux types de problème n'a de solveur temporel, il n'y a donc rien à configurer dans l'onglet **Problème**.

### 2.2 Affecter le matériau

Un matériau doit être affecté à toutes les entités du modèle, aux surfaces comme au volume. Sinon, le solveur refuse de démarrer avec l'erreur **Entité ... n'a aucun matériau affecté.**

1. Dans l'**arbre du modèle**, cliquez sur **Surface 1**, puis cliquez sur **Volume 1** en maintenant _Maj_ pour sélectionner toutes les entités.
2. Ouvrez l'onglet **Matériau** à droite de la fenêtre principale.
3. Cochez **Copper** (cuivre).

![Matériau](image-EM-Material.png)

Sélectionnez **Copper** dans la liste pour voir ses propriétés. L'électrostatique en utilise trois :

| Propriété | Valeur pour le cuivre | Utilisation |
|---|---|---|
| Relative permittivity (permittivité relative) | `1` | détermine le champ électrique |
| Electrical conductivity (conductivité électrique) | `5,95948e+07` `[S/m]` | convertit le champ en densité de courant |
| Density (masse volumique) | `8 960` `[kg/m^3]` | doit être présente, n'est jamais lue |

La magnétostatique n'a besoin d'aucune propriété de matériau : elle travaille dans le vide et ne reprend que la densité de courant.

### 2.3 Affecter les conditions aux limites

La seule condition aux limites qui rend le problème soluble est **Electric potential** (potentiel électrique). Un potentiel n'est défini qu'à une constante additive près ; il faut donc en imposer au moins un, et deux valeurs différentes sont nécessaires pour faire circuler un courant. Affectez-les aux entités **surfaciques** :

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Pour chaque entité : sélectionnez-la dans l'**arbre du modèle**, ouvrez l'onglet **Conditions aux limites**, cochez **Electric potential**, sélectionnez la condition pour afficher sa valeur dans la partie inférieure de l'onglet, puis double-cliquez sur la valeur, saisissez la nouvelle et cliquez sur une zone vide de l'onglet pour valider. Un potentiel nouvellement affecté vaut au départ `1` `[V]`.

![Conditions aux limites](image-EM-Boundary_conditions.png)

N'affectez pas de **Charge density** (densité de charge). Un conducteur dont les potentiels d'extrémité sont imposés ne porte aucune charge d'espace, et le potentiel est alors une droite entre les deux extrémités.

La magnétostatique n'a aucune condition aux limites, initiale ou d'environnement qui lui soit propre. Les conditions **Electric potential** et **Charge density** de la liste appartiennent à la tâche d'électrostatique et agissent sur le champ magnétique par l'intermédiaire de la densité de courant.

### 2.4 Prévoir le résultat

Avant de lancer la résolution, calculez ce que le solveur devrait indiquer. Les valeurs découlent de la loi d'Ohm pour une barre uniforme de longueur `L` = 0,1 `[m]` et de section `A` = 1e-4 `[m^2]`, soumise à une différence de potentiel `U` = 0,01 `[V]`, avec la conductivité du cuivre `sigma` = 5,95948e7 `[S/m]` :

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

Près de la surface, au milieu d'une longue face, la densité de flux magnétique est de l'ordre de la valeur obtenue pour un conducteur rond de rayon `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Comme la section est carrée et non ronde, la valeur calculée est un peu plus faible.

Le courant est élevé, car une barre de cuivre massive est un excellent conducteur et `0,01` `[V]` à ses bornes constituent pratiquement un court-circuit. Un modèle électrostatique calcule sans broncher des situations qui détruiraient la pièce réelle.

## 3. Résoudre le problème

**Menu :** _Solution -> Démarrer le solveur_

Le modèle doit être enregistré avant que le solveur puisse démarrer. Un modèle déjà enregistré auparavant l'est de nouveau automatiquement. La boîte de dialogue **Démarrer le solveur** s'affiche ensuite.

![Démarrer le solveur](image-EM-Start_solver.png)

La boîte de dialogue liste trois avertissements : **Electro-statics: Aucune condition aux limites implicite affectée.**, **Magneto-statics: Aucune condition aux limites explicite affectée.** et **Magneto-statics: Aucune condition aux limites implicite affectée.** Ils sont attendus pour cette configuration : seuls des potentiels explicites sont utilisés et la magnétostatique n'a besoin d'aucune condition aux limites. Cliquez sur **OK** pour démarrer le solveur.

Le solveur s'exécute en arrière-plan et sa sortie est affichée dans l'onglet **Sortie du processus** sous la zone 3D. Les deux tâches sont résolues l'une après l'autre : d'abord la tâche d'électrostatique, qui affiche les statistiques du potentiel électrique, du champ électrique, de la densité de courant, de l'énergie électrique, de la résistivité électrique et de la chaleur Joule, puis la tâche de magnétostatique, qui évalue l'intégrale de Biot-Savart pour les 1693 cellules parcourues par le courant aux 517 nœuds et affiche les statistiques du champ magnétique. Le calcul est terminé lorsque la sortie se termine par **SOLVER - END** ; il dure moins d'une seconde sur ce maillage.

![Sortie du processus](image-EM-Process_output.png)

Les valeurs affichées par la tâche d'électrostatique sont celles prévues à l'étape 2.4 : la médiane du champ électrique est de `0,1` `[V/m]`, la densité de courant de `5,95948e+06` `[A/m^2]`, la résistivité électrique de `1,678e-08` `[V*m/A]` et la chaleur Joule de `595948` `[W/m^3]`. Le minimum de ces variables d'élément est `0`, car les éléments surfaciques d'une surface d'épaisseur nulle ne transportent aucun courant. Le maximum du champ magnétique est de `0,0205` `[T]`.

La sortie du dernier calcul peut être consultée plus tard avec **Menu :** _Rapport -> Fichier journal du solveur_.

Si **Magnetic field** (champ magnétique) est nul et que le journal signale qu'aucun élément ne transporte de courant, vérifiez que les deux potentiels sont différents et que le matériau a une conductivité électrique.

## 4. Exploiter les résultats

Les résultats s'appliquent, dans l'onglet **Résultats**, aux entités sélectionnées dans l'**arbre du modèle**. Revenez à l'onglet **Modèle** sous la zone 3D, décochez **Surfaces**, cochez **Volumes** et sélectionnez **Volume 1**. Ouvrez l'onglet **Résultats**. Le menu déroulant en haut liste les variables calculées :

- **Electric potential - Scalaire** (potentiel électrique)
- **Electric field - Vecteur [3]** (champ électrique)
- **Current density - Vecteur [3]** (densité de courant)
- **Electric energy - Scalaire** (énergie électrique)
- **Electrical resistivity - Scalaire** (résistivité électrique)
- **Joule heat - Scalaire** (chaleur Joule)
- **Magnetic field - Vecteur [3]** (champ magnétique)

Chaque variable conserve ses propres réglages d'affichage : cochez donc **Carte de couleurs** et **Afficher la légende** pour chaque variable que vous souhaitez voir, et décochez **Afficher la légende** en passant à une autre variable pour éviter plusieurs légendes dans la zone 3D.

### 4.1 Potentiel électrique

Sélectionnez **Electric potential - Scalaire**, cochez **Carte de couleurs** et **Afficher la légende**.

Le potentiel décroît linéairement de `10` `[mV]` à l'extrémité **Supply** à `0` à l'extrémité **Ground**, avec des plans équipotentiels perpendiculaires à l'axe de la barre. Toute courbure dans cette barre uniforme signifierait que le maillage n'est pas connecté comme prévu.

![Potentiel électrique](image-EM-Electric_potential.png)

### 4.2 Champ électrique, densité de courant, résistivité et chaleur Joule

Sélectionnez les autres variables de la même manière. **Electric field** et **Current density** sont des variables vectorielles calculées sur les éléments ; chaque élément est donc dessiné d'une seule couleur. Ce sont deux densités, indépendantes de la taille des éléments ; la plage de couleurs va donc jusqu'à `0,1` `[V/m]` et `5,95948e+06` `[A/m^2]`, comme prévu à l'étape 2.4. La barre est colorée uniformément, car le courant traverse sa section de façon uniforme.

**Electrical resistivity** est le moyen le plus rapide de vérifier que le matériau a bien atteint les éléments. Elle vaut `1/5,95948e7` = `1,678e-8` `[V*m/A]` sur chaque élément, quel que soit le champ. **Joule heat** est la densité de puissance dissipée `sigma * E^2` = `5,95948e5` `[W/m^3]` ; multipliée par le volume de la barre (`1e-5` `[m^3]`), elle donne les `5,96` `[W]` de l'étape 2.4. Pour l'utiliser dans une analyse thermique, ajoutez **Heat transfer** après **Electro-statics** dans la boîte de dialogue **Sélectionner le problème** ; voir le tutoriel **Multiphysique**.

### 4.3 Champ magnétique

Sélectionnez **Magnetic field - Vecteur [3]**. Il est stocké aux nœuds ; chaque nœud a donc une valeur et le tracé est lisse. Cochez **Carte de couleurs** et **Afficher la légende**. La plage de couleurs va d'environ `3,6e-8` `[T]` à `0,0205` `[T]`.

![Champ magnétique](image-EM-Magnetic_field.png)

À quoi s'attendre :

- Le champ **tourne autour de la barre**, perpendiculairement au courant, dans le sens donné par la règle de la main droite.
- Il est **nul sur l'axe** (bleu au centre des faces d'extrémité) et croît vers la surface, où il est maximal, le long du milieu des longues faces.
- Il est **plus faible près des extrémités** de la barre qu'au milieu. Le modèle ne contient que la barre elle-même : le courant apparaît donc à une extrémité et disparaît à l'autre, et les conducteurs d'alimentation qui fermeraient la boucle sont absents. Le résultat est uniquement le champ du conducteur modélisé.
- La valeur maximale, `20,5` `[mT]`, est inférieure d'environ 15 % aux `24` `[mT]` estimés pour un conducteur rond à l'étape 2.4, car la section carrée place une grande partie du courant plus loin de la surface qu'une section ronde.

### 4.4 Champ vectoriel

Un champ vectoriel représente une variable vectorielle sous forme de flèches, ce qui montre la circulation du champ magnétique.

**Menu :** _Géométrie -> Champ vectoriel -> Créer un champ vectoriel_

Dans l'**Éditeur de champ vectoriel**, sélectionnez **Volume 1** dans la liste **Modèle** et **Magnetic field** dans la liste **Variables** (elle contient les variables vectorielles de l'entité : **Electric field**, **Current density** et **Magnetic field**), laissez **Champ vectoriel 3D** coché et cliquez sur **OK**.

![Créer un champ vectoriel](image-EM-Create_vector_field.png)

Le champ vectoriel est ajouté à l'**arbre du modèle** sous **Champs vectoriels**. Décochez **Volumes**, cochez **Champs vectoriels** et sélectionnez **Magnetic field**. Cochez **Carte de couleurs** et **Pointes des flèches** (dans **Propriétés d'affichage** sous l'arbre) et, si les flèches sont trop grandes, réduisez l'**Échelle de déformation et des flèches**.

![Champ vectoriel du champ magnétique](image-EM-Magnetic_vector_field.png)

Procédez de la même façon avec **Current density** pour voir le sens du courant, de l'extrémité **Supply** vers l'extrémité **Ground**.

## 5. Créer un rapport

Mettez d'abord la zone 3D dans l'état que vous souhaitez publier, car le rapport en contient une image : cochez uniquement **Volumes** (décochez **Champs vectoriels**), sélectionnez **Volume 1** et affichez la variable à présenter, ici **Magnetic field** avec **Carte de couleurs** et **Afficher la légende**.

**Menu :** _Rapport -> Créer un rapport_

Le logiciel peut produire des rapports dans plusieurs formats (HTML, Markdown, ODT et PDF), tous cochés par défaut. Cette fois, un document **PDF** suffit : décochez tous les formats sauf **Portable Document Format(PDF)** et cliquez sur **Ok**.

![Créer un rapport](image-EM-Create_report.png)

Une fois le rapport créé, le message **Documents have been generated.** (Les documents ont été créés) s'affiche. Fermez-le en cliquant sur **OK**.

![Rapport créé](image-EM-Create_report-done.png)

Les documents créés ne s'affichent pas automatiquement. Pour les consulter, ouvrez l'onglet **Documents** à gauche de la fenêtre principale, où ils sont listés sous le nom du modèle (**Bar**) : le rapport (**Bar.pdf**) sous **Documents** et l'image de la zone 3D utilisée dans le rapport (**Bar-00000001.png**) sous **Images**. Double-cliquez sur le document à afficher.

![Arbre des documents](image-EM-Document_tree.png)

Le menu **Rapport** offre des vues plus spécifiques utilisables en complément du rapport : **Statistiques du modèle**, **Fichier journal du solveur**, **Convergence du solveur** et **Points de surveillance**.

## 6. Dépannage

| Symptôme | Cause |
|---|---|
| **Entité ... n'a aucun matériau affecté.** au démarrage du solveur | un matériau doit être affecté à chaque entité, aux surfaces comme au volume |
| La résolution de l'électrostatique ne converge pas | aucune condition **Electric potential** n'est affectée |
| Toute la barre est au même potentiel | un seul potentiel a été affecté, ou les deux ont la même valeur |
| **Entité a un matériau affecté auquel il manque des propriétés requises.** | il manque au matériau la permittivité relative, la conductivité électrique ou la masse volumique |
| Le potentiel est nul sauf sur les faces imposées | l'entité a une permittivité relative nulle et donc aucune rigidité |
| La résistivité électrique est nulle partout | la conductivité électrique est nulle, aucun courant ne circule |
| Le champ magnétique est nul partout | pas de densité de courant : les potentiels sont égaux ou le matériau n'a pas de conductivité électrique |
| **Electro-statics** ne peut pas être décoché seul | normal, **Magneto-statics** en a besoin |
| Le champ magnétique est plus faible aux extrémités de la barre | normal, le trajet du courant est ouvert, voir 4.3 |

## 7. Pour aller plus loin

- Les manuels théoriques **Électrostatique** et **Magnétostatique** décrivent les équations, toutes les données d'entrée et les limitations des deux solveurs, et montrent comment vérifier le champ magnétique à distance du conducteur.
- Le tutoriel **Multiphysique** enchaîne **Electro-statics** avec **Heat transfer** et **Stress analysis** pour montrer l'effet thermique du courant.
- Les valeurs en un point peuvent être lues avec des **points de surveillance**, définis avec **Menu :** _Problème -> Définir les points de surveillance_ et affichés avec **Menu :** _Rapport -> Points de surveillance_.
- Le champ magnétique peut être montré dans l'espace autour du conducteur en maillant une région d'air comme entité volumique distincte, avec un matériau sans conductivité électrique ; voir la section **Résultats et enregistrements** du manuel **Magnétostatique**.
