# Matrixlöser der Probleme einrichten

Konfiguriert die Details des Matrixlösers für das ausgewählte Modell. Die Optionen können sich je nach angewendetem **Problemtyp** unterscheiden.

Der Löser überführt ein Problem in ein großes lineares Gleichungssystem, das iterativ gelöst wird. Zwei Verfahren werden verwendet:

- **CG** - zum Beispiel Wärme, Spannung, Elektrostatik und Potentialprobleme.
- **GMRES** - zum Beispiel Strömung sowie vom Fluid transportierte Wärme oder Partikel. Seine Arbeit gliedert sich in **Anzahl der inneren Iterationen** und **Anzahl der äußeren Iterationen**. Mehr innere Iterationen helfen, Konvergenz zu erreichen, benötigen aber mehr Speicher.

Gemeinsame Einstellungen:

- **Konvergenzwert** - die Iterationen enden, wenn der Fehler unter diesen Wert sinkt. Ein kleinerer Wert ist genauer, aber langsamer.
- **Ausgabefrequenz des Lösers** - wie oft der Fortschritt ausgegeben wird.

Die Standardwerte eignen sich für die meisten Probleme. Konvergiert der Löser nicht, prüfen Sie Netzqualität und Randbedingungen, bevor Sie die Anzahl der Iterationen erhöhen.
