# Synchroniser les normales

Cette action parcourt tous les éléments de surface voisins (connectés) et synchronise leurs normales pour qu'elles pointent dans une direction « similaire ».

Toutes les surfaces des modèles sélectionnés sont traitées, aucune entité n'a besoin d'être sélectionnée. Sur les corps fermés, les normales sont orientées vers l'extérieur.

Les normales incohérentes sont fréquentes dans une géométrie importée et se reconnaissent aux taches argentées sur la surface, car la face arrière des éléments est affichée en argenté. Elles peuvent par exemple entraîner un mauvais sens de la pression. La modification peut être annulée avec **Annuler**.
