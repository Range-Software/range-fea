# Modell öffnen
Öffnet ein zuvor gespeichertes Modell.

Neben Range-Modelldateien kann auch Geometrie in den Formaten RAW, STL und STEP (*.step, *.stp) geöffnet werden. Volumenkörper und Schalen aus STEP-Dateien werden trianguliert, jeder Körper wird zu einer eigenen Oberfläche und die Koordinaten werden in Meter umgerechnet.

Das geöffnete Modell wird der aktuellen Sitzung hinzugefügt, bereits geöffnete Modelle bleiben geöffnet. Wurde die Datei mit einer neueren Programmversion erstellt, ist eine Bestätigung erforderlich, da einige Daten möglicherweise nicht richtig gelesen werden.

Es empfiehlt sich, importierte Geometrie nach dem Öffnen mit **Sich schneidende Elemente suchen** und **Degenerierte Elemente suchen** zu prüfen. RAW- und STL-Dateien enthalten keine Einheiten, ihre Koordinaten werden als Meter interpretiert; zum Umrechnen dient **Skalieren, verschieben, drehen**.
