# Fusionner les nœuds proches

Fusionne en un seul nœud les nœuds dont la distance mutuelle est inférieure à la tolérance indiquée.

Définissez la **Tolérance** en mètres. La boîte de dialogue propose la plus petite distance entre nœuds trouvée dans le modèle. L'action s'applique à tous les modèles sélectionnés.

La fusion relie les surfaces qui ne font que se toucher et ferme les interstices étroits, ce qui est souvent nécessaire pour une géométrie importée de fichiers STL. **Si la tolérance est trop grande**, les petits détails du modèle sont perdus. Commencez par une petite valeur et augmentez-la progressivement.

Le nombre de nœuds fusionnés est écrit dans la sortie de l'application. La modification peut être annulée avec **Annuler**.
