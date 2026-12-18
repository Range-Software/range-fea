# Fermer le trou

Ferme un trou dans la surface.

Pour fermer un trou, son arête doit d'abord être sélectionnée (pointée).

![Trou dans la surface](image-surface_hole.png)

Pour pointer une arête, maintenez **Ctrl + Maj** (**⌘ Command + ⇧ Shift** sous macOS) et cliquez sur le bord du trou. Une seule arête suffit, le reste du contour est trouvé automatiquement. Les trous sont fermés un par un.

Le trou est comblé par des triangles qui n'utilisent que les nœuds existants de son contour. Les trous plans donnent le meilleur résultat ; dans un grand trou courbe, la nouvelle partie ne suit pas la courbure. Utilisez **Remailler la surface** pour améliorer la forme des nouveaux éléments.

Seule une surface fermée peut être remplie d'un maillage volumique. La modification peut être annulée avec **Annuler**.
