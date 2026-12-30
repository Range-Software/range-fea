# Modell öffnen
Öffnet ein zuvor gespeichertes Modell.

Neben Range-Modelldateien kann auch Geometrie in den Formaten RAW, STL und STEP (*.step, *.stp) geöffnet werden. Volumenkörper und Schalen aus STEP-Dateien werden trianguliert, jeder Körper wird zu einer eigenen Oberfläche und die Koordinaten werden in Meter umgerechnet.

Enthält die Sitzung bereits Modelle, fragt das Programm, ob sie durch das geöffnete Modell ersetzt werden sollen (**Ersetzen**) oder ob es ihnen hinzugefügt werden soll (**Hinzufügen**). Ersetzte Modelle werden geschlossen und ihre nicht gespeicherten Änderungen gehen verloren, jedoch erst, nachdem das neue Modell erfolgreich geladen wurde. Während der Solver läuft, können Modelle nicht ersetzt werden. Wurde die Datei mit einer neueren Programmversion erstellt, ist eine Bestätigung erforderlich, da einige Daten möglicherweise nicht richtig gelesen werden.

Es empfiehlt sich, importierte Geometrie nach dem Öffnen mit **Sich schneidende Elemente suchen** und **Degenerierte Elemente suchen** zu prüfen. RAW- und STL-Dateien enthalten keine Einheiten, ihre Koordinaten werden als Meter interpretiert; zum Umrechnen dient **Skalieren, verschieben, drehen**.
