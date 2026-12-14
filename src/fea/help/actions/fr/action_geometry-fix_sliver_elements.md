# Corriger les éléments dégénérés

Recherche les éléments dégénérés et les corrige automatiquement.

Un élément est considéré comme dégénéré lorsque son plus petit angle est inférieur à l'**Angle de dégénérescence**, ou lorsque certains de ses nœuds de coin coïncident.

* **Triangles et quadrilatères** - le plus petit angle aux sommets.
* **Tétraèdres** - le plus petit des angles aux sommets de leurs faces et des angles dièdres entre leurs faces. Un tétraèdre plat est détecté même lorsque toutes ses arêtes ont des longueurs similaires.

Un élément dégénéré est corrigé en fusionnant les deux nœuds de sa plus courte arête. La fusion déplace des nœuds, la forme peut donc changer légèrement.

L'angle initial est la valeur avec laquelle les éléments dégénérés sont mis en évidence dans le modèle, réglée dans les *Paramètres de l'application* sous *Mettre en évidence les éléments dégénérés sous l'angle* (5° par défaut). Pendant la modification de l'angle, la boîte de dialogue indique combien d'éléments sont dégénérés, ainsi que le plus petit angle et l'angle médian des éléments du modèle.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  où : α = plus petit angle
```
