# Chiudi foro

Chiude un foro nella superficie.

Per chiudere un foro è necessario prima selezionarne il bordo.

![Foro nella superficie](image-surface_hole.png)

Per contrassegnare uno spigolo, tenere premuto **Ctrl + Maiusc** (**⌘ Command + ⇧ Shift** su macOS) e fare clic sul bordo del foro. Basta uno spigolo, il resto del contorno viene trovato automaticamente. I fori vengono chiusi uno alla volta.

Il foro viene riempito con triangoli che usano solo i nodi esistenti sul suo contorno. I fori piani danno il risultato migliore; in un grande foro curvo la nuova parte non segue la curvatura. Usare **Rigenera mesh superficie** per migliorare la forma dei nuovi elementi.

Solo una superficie chiusa può essere riempita con una mesh di volume. La modifica può essere annullata con **Annulla**.
