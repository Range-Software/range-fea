# Fusionner les nœuds

Fusionne les nœuds pointés en un seul nœud.

Pointez d'abord des nœuds dans la zone 3D : maintenez **Ctrl + Alt** (**⌘ Command + ⌥ Option** sous macOS) et cliquez dessus. Au moins deux nœuds du même modèle doivent être pointés. Si des nœuds sont pointés dans plusieurs modèles, ils sont fusionnés séparément dans chacun.

Le nœud obtenu est placé au centre de tous les nœuds fusionnés, et les éléments qui leur sont reliés s'étirent vers lui. Les éléments dont les nœuds se confondent passent à un type plus simple, par exemple un triangle devient une ligne. Ces éléments sont déplacés dans une entité distincte nommée **Downgraded**.

L'action est utile pour fermer à la main un interstice étroit ou supprimer un élément minuscule. Pour fusionner tous les nœuds plus proches qu'une distance donnée, utilisez **Fusionner les nœuds proches**. La modification peut être annulée avec **Annuler**.
