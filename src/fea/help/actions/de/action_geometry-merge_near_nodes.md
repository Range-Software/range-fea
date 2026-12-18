# Nahe Knoten zusammenführen

Führt Knoten, deren Abstand voneinander kleiner als die angegebene Toleranz ist, zu einem Knoten zusammen.

Legen Sie **Toleranz** in Metern fest. Der Dialog schlägt den kleinsten im Modell gefundenen Knotenabstand vor. Die Aktion wird auf alle ausgewählten Modelle angewendet.

Das Zusammenführen verbindet Flächen, die sich nur berühren, und schließt schmale Lücken, was bei aus STL-Dateien importierter Geometrie oft nötig ist. **Bei zu großer Toleranz** gehen kleine Details des Modells verloren. Beginnen Sie mit einem kleinen Wert und erhöhen Sie ihn schrittweise.

Die Anzahl der zusammengeführten Knoten wird in die Anwendungsausgabe geschrieben. Die Änderung kann mit **Rückgängig** zurückgenommen werden.
