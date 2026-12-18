# Dessiner un hexaèdre

Dessine un objet **hexaèdre**.


Un objet **hexaèdre** est une entité surface composée d'au moins 6 **éléments quadrilatères**.


Le nombre d'éléments est déterminé par le nombre de divisions axiales.

- **Position** - position du bloc dans l'espace.
- **Taille X**, **Taille Y**, **Taille Z** - dimensions en mètres. Des valeurs égales donnent un cube.
- **Divisions X**, **Divisions Y**, **Divisions Z** - nombre d'éléments le long de chaque arête.

L'objet ne contient que la surface. Pour le remplir d'éléments de volume, utilisez **Générer un maillage tétraédrique**.

L'objet est d'abord seulement préparé : il est affiché dans la zone 3D et dans le panneau **Dessiner un objet**, où un double-clic permet de modifier ses paramètres. Plusieurs objets peuvent être préparés avant d'être ajoutés. **OK** ajoute tous les objets préparés aux modèles sélectionnés, **Annuler** les abandonne. Si **Fusionner les nœuds proches** est coché, les nœuds situés à la même position sont fusionnés, de sorte que les nouveaux objets sont reliés à la géométrie existante.
