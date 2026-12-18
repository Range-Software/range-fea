# Reconstruire la surface

Cette action triangule de nouveau les surfaces sélectionnées. Elle fusionne les éléments coplanaires, supprime les nœuds qui ne définissent pas la forme (nœuds à l'intérieur de régions planes et sur des arêtes droites) et supprime les éléments minuscules ou effilés.

Les nœuds existants ne sont jamais déplacés ; seule l'option de maillage de qualité crée de nouveaux nœuds. Les nœuds et arêtes partagés avec d'autres entités (points, lignes, surfaces non sélectionnées) sont conservés, les surfaces fermées restent fermées et aucune nouvelle auto-intersection n'est créée. Seuls les triangles linéaires sont traités et le maillage volumique doit d'abord être supprimé.

* **Tolérance angulaire** - angle maximal entre les normales d'éléments coplanaires et entre les directions d'arêtes colinéaires.
* **Tolérance de distance** - distance maximale d'un nœud à un plan (une droite) pour qu'il soit considéré comme coplanaire (colinéaire).
* **Longueur d'arête minimale** - les arêtes plus courtes que cette valeur sont contractées. Les détails plus petits que cette valeur peuvent disparaître.
* **Angle de dégénérescence** - les éléments dont le plus petit angle est inférieur à cette valeur sont considérés comme effilés.
* **Triangulation de Delaunay** - termine par une triangulation de Delaunay de la surface : les arêtes dont la somme des angles opposés dépasse 180 degrés sont basculées, à condition que la forme soit conservée dans la tolérance de distance.
* **Maillage de qualité (insérer des nœuds)** - insère de nouveaux nœuds (raffinement de Delaunay) de sorte que le plus petit angle des éléments soit au moins égal à **Angle de qualité** et que les arêtes ne dépassent pas **Longueur d'arête maximale** (zéro signifie sans limite). Les nouveaux nœuds sont placés sur la surface existante et sur les arêtes vives droites, la forme est donc conservée. Les arêtes partagées avec des entités non sélectionnées ne sont pas divisées. Les surfaces courbes composées de facettes inclinées individuellement ne peuvent être améliorées que partiellement : les facettes étroites plus longues que la longueur d'arête maximale ne sont pas divisées, car leurs morceaux seraient effilés. Utilisez **Remailler la surface** pour celles-ci.

Les tolérances par défaut sont relatives à la taille des surfaces sélectionnées. Des tolérances plus grandes donnent des surfaces plus simplifiées.

Pour situer les valeurs, la boîte de dialogue indique la taille des surfaces sélectionnées, le nombre de leurs éléments, ainsi que la plage et la médiane de leurs longueurs d'arête et des plus petits angles des éléments. Sous chaque valeur, elle indique pendant la saisie ce que celle-ci signifie pour les surfaces sélectionnées : combien d'éléments voisins sont traités comme coplanaires, la tolérance de distance par rapport à la taille des surfaces sélectionnées, combien d'arêtes seront contractées, combien d'éléments sont effilés et combien d'éléments et d'arêtes ne respectent pas encore l'angle de qualité et la longueur d'arête maximale.
