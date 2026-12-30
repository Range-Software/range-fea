# Ouvrir un modèle
Ouvre un modèle enregistré précédemment.

Outre les fichiers de modèle Range, il est possible d'ouvrir une géométrie aux formats RAW, STL et STEP (*.step, *.stp). Les solides et coques des fichiers STEP sont triangulés, chaque corps devient une surface distincte et les coordonnées sont converties en mètres.

Si la session contient déjà des modèles, le programme demande s'il faut les remplacer par le modèle ouvert (**Remplacer**) ou l'ajouter à ceux-ci (**Ajouter**). Les modèles remplacés sont fermés et leurs modifications non enregistrées sont perdues, mais seulement une fois le nouveau modèle chargé avec succès. Les modèles ne peuvent pas être remplacés pendant que le solveur est en cours d'exécution. Si le fichier a été créé par une version plus récente du programme, une confirmation est demandée, car certaines données peuvent être mal lues.

Après l'ouverture d'une géométrie importée, il est conseillé de la vérifier avec **Rechercher les éléments sécants** et **Rechercher les éléments dégénérés**. Les fichiers RAW et STL ne contiennent pas d'unités et leurs coordonnées sont considérées comme des mètres ; utilisez **Mettre à l'échelle, translater, pivoter** pour les convertir.
