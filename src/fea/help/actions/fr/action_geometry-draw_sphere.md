# Dessiner une sphère

Dessine un objet **sphère**.


Un objet **sphère** est une entité surface composée d'**éléments triangulaires**.

- **Position** - centre de la sphère.
- **Rayon** - rayon en mètres.
- **Raffinement** - nombre d'étapes de raffinement, de 1 à 5. Chaque étape divise tous les triangles en plus petits : la sphère devient plus ronde, mais le nombre d'éléments augmente vite.

L'objet ne contient que la surface. Pour le remplir d'éléments de volume, utilisez **Générer un maillage tétraédrique**.

L'objet est d'abord seulement préparé : il est affiché dans la zone 3D et dans le panneau **Dessiner un objet**, où un double-clic permet de modifier ses paramètres. Plusieurs objets peuvent être préparés avant d'être ajoutés. **OK** ajoute tous les objets préparés aux modèles sélectionnés, **Annuler** les abandonne. Si **Fusionner les nœuds proches** est coché, les nœuds situés à la même position sont fusionnés, de sorte que les nouveaux objets sont reliés à la géométrie existante.
