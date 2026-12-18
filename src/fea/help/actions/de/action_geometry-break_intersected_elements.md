# Sich schneidende Elemente auftrennen

Findet sich schneidende Flächenelemente und trennt (repariert) sie.

Einander kreuzende Elemente werden entlang ihres Schnitts geteilt, sodass die Flächen dort gemeinsame Knoten und Kanten haben. Auf einer Fläche mit sich schneidenden Elementen kann kein korrektes Volumennetz erzeugt werden.

**Anzahl der Iterationen** begrenzt, wie oft die Suche wiederholt wird, da durch das Teilen weitere Schnitte sichtbar werden können. Der Standardwert ist 3. Bleiben Schnitte übrig, führen Sie die Aktion mit einem höheren Wert erneut aus. Prüfen Sie das Ergebnis mit **Sich schneidende Elemente suchen**.

Beim Teilen können kleine oder schmale Elemente entstehen. Verbessern Sie sie mit **Fläche neu vernetzen**. Die Änderung kann mit **Rückgängig** zurückgenommen werden.
