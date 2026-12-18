# Dessiner un cercle

Dessine un objet **cercle**.


Un objet **cercle** est une entité surface composée de N éléments triangulaires (simplexes), N étant égal au nombre de divisions angulaires.

- **Position et direction du nœud central** - centre du cercle et normale de son plan.
- **Rayon** - distance du bord au centre.
- **Angle de début**, **Angle de fin** - limites d'un secteur. Les valeurs 0° et 360° donnent un cercle complet.
- **Divisions angulaires** - nombre de triangles. Un nombre plus élevé donne un bord plus lisse.

L'objet est d'abord seulement préparé : il est affiché dans la zone 3D et dans le panneau **Dessiner un objet**, où un double-clic permet de modifier ses paramètres. Plusieurs objets peuvent être préparés avant d'être ajoutés. **OK** ajoute tous les objets préparés aux modèles sélectionnés, **Annuler** les abandonne. Si **Fusionner les nœuds proches** est coché, les nœuds situés à la même position sont fusionnés, de sorte que les nouveaux objets sont reliés à la géométrie existante.
