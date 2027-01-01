# Matrixlöser der Probleme einrichten

Konfiguriert die Details des Matrixlösers für das ausgewählte Modell. Die Optionen können sich je nach angewendetem **Problemtyp** unterscheiden.

Der Löser überführt ein Problem in ein großes lineares Gleichungssystem, das iterativ gelöst wird. Zwei Verfahren werden verwendet:

- **CG** - zum Beispiel Wärme, Spannung, Elektrostatik und Potentialprobleme.
- **GMRES** - zum Beispiel Strömung, Wärmestrahlung sowie vom Fluid transportierte Wärme oder Partikel. Seine Arbeit gliedert sich in **Anzahl der inneren Iterationen** und **Anzahl der äußeren Iterationen**. Mehr innere Iterationen helfen, Konvergenz zu erreichen, benötigen aber mehr Speicher. Standard sind 200 innere Iterationen. Ihre Anzahl wird verringert, was das Protokoll meldet, wenn sie mehr als ein Viertel des Arbeitsspeichers belegen würden. Mit früheren Versionen gespeicherte Modelle behalten ihre Anzahl, meist 10, was oft zu wenig ist.

Gemeinsame Einstellungen:

- **Konvergenzwert** - die Iterationen enden, wenn der Fehler unter diesen Wert sinkt. Der Fehler ist der Rest der Gleichungen im Verhältnis zu ihrer rechten Seite (Lasten, Quellen und vorgegebene Werte). Ein kleinerer Wert ist genauer, aber langsamer.
- **Ausgabefrequenz des Lösers** - wie oft der Fortschritt ausgegeben wird.

Die Standardwerte eignen sich für die meisten Probleme. Konvergiert der Löser nicht, prüfen Sie Netzqualität und Randbedingungen, bevor Sie die Anzahl der Iterationen erhöhen.

Das Löserprotokoll zeigt eine Warnung, wenn die Iterationen mit einem Fehler über dem Konvergenzwert enden. Das Ergebnis kann dann ungenau sein. In einer Aufgabengruppe mit mehreren Iterationen schaden Warnungen der ersten nicht, wenn die letzten keine haben.
