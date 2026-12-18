# Range-Netzgenerator - Theoriehandbuch und Benutzerhandbuch

Dieses Dokument beschreibt den Tetraeder-Netzgenerator von Range FEA,
`range-element-lib`: die Geometrie, die er akzeptiert, die Algorithmen, mit
denen er diese Geometrie mit Elementen füllt, die Bedeutung seiner
Qualitätseinstellungen, die grafische Benutzeroberfläche und ein ausgearbeitetes
Vernetzungsbeispiel.

Der Generator **Range** wird von **3D-Netz erzeugen** verwendet, um Volumennetze
aus Tetraedern zu erzeugen.

Der Generator bereitet die Diskretisierung vor, auf der ein physikalisches
Problem gelöst wird. Er löst keine Feldgleichung, weist keine Materialien zu und
weist nicht nach, dass eine Lösung von ihrem Netz unabhängig ist. Diese Teile
einer Analyse erklären die jeweiligen Problemhandbücher, etwa
[Fluidströmung](theory_fluid.md) und [Wärmeübertragung](theory_heat.md).

**Inhalt**

1. [Theoretische Grundlagen](#1-theoretische-grundlagen)
2. [Grafische Benutzeroberfläche](#2-grafische-benutzeroberfläche)
3. [Tutorial - einen Einheitswürfel
   vernetzen](#3-tutorial---einen-einheitswürfel-vernetzen)
4. [Ein Netz prüfen](#4-ein-netz-prüfen)
5. [Einschränkungen und Fehlerbehebung](#5-einschränkungen-und-fehlerbehebung)
6. [Bibliotheksschnittstelle](#6-bibliotheksschnittstelle)

---

## 1. Theoretische Grundlagen

### 1.1 Gebiet, Eingabegeometrie und Zwangsbedingungen

`Omega` sei das zu vernetzende dreidimensionale Gebiet. Sein Rand ist durch
ebene Dreiecke gegeben. Weitere Dreiecke können innerhalb von `Omega`
Materialien oder Teilgebiete trennen, und vorgeschriebene Kanten können Linien
oder geometrische Merkmale darstellen, die die Vernetzung überstehen müssen.

Diese Beschreibung ist ein **stückweise linearer Komplex**: Die Geometrie
besteht aus Punkten, geraden Strecken und ebenen Teilen. Eine gekrümmte
CAD-Fläche wird durch ihre Flächendreiecke dargestellt; der Generator kennt
keine zugrunde liegende CAD-Fläche, auf die er einen neuen Knoten projizieren
könnte.

| Eingabe | Bedeutung |
|---|---|
| Knoten | Koordinaten, eine optionale Punktmarkierung und ein optionaler positiver Netzgrößenwert |
| Dreiecke | Der Außenrand und innere Grenzflächen, mit Flächenmarkierungen |
| Kanten | Vorgeschriebene Strecken, mit Linienmarkierungen |
| Vorhandene Tetraeder | Optionale Quellvolumen und Grenzflächen für die Rekonstruktion |

Markierungen sind ganzzahlige Kennungen. Mit ihnen ordnet die Anwendung erzeugte
Entitäten wieder den Punkt-, Linien-, Flächen- und Volumengruppen zu. Die
Bibliothek selbst interpretiert eine Markierung nicht als Material,
Randbedingung oder physikalische Einheit.

Eine Fläche muss **geschlossen und konform** sein. Dreiecke dürfen sich in einer
gemeinsamen Ecke oder entlang einer vollständigen gemeinsamen Kante treffen.
Eine Überschneidung, eine Lücke oder eine Ecke im Inneren der Kante eines
anderen Dreiecks ohne passende Teilung ergibt keinen konformen Rand. Auch
explizite Linienbedingungen auf einer Fläche brauchen eine passende
Flächenkonnektivität. Eine einheitliche Orientierung der Fläche wird empfohlen.

Zu unterscheiden ist zwischen den Eingabeanforderungen der Bibliothek und dem
Ablauf in der Anwendung. **Flächenintegrität prüfen** kann in der Anwendung
versuchen, sich schneidende Elemente zu teilen, bevor der Generator aufgerufen
wird. Diese Vorverarbeitung gehört zu `range-model-lib`; `RTetraMesher` selbst
führt sie nicht aus.

### 1.2 Tetraeder und geometrische Maße

Ein lineares Tetraeder hat die vier Eckpositionen `a`, `b`, `c` und `d`.
Definiert seien

```
u = b - a
v = c - a
w = d - a

D = det[ u v w ]
V = D / 6
```

Der Generator ordnet die Ausgabeecken so, dass `D > 0` gilt. Eine Determinante
von null bedeutet ein flaches Tetraeder, eine negative Determinante eine
umgekehrte Eckenreihenfolge. Die numerische Diagnose weist auch nicht endliche
Volumen zurück.

Die sechs Kantenlängen sind `l_ij = |x_j - x_i|`. Zwei vom Generator verwendete
Formmaße dürfen nicht verwechselt werden:

| Maß | Definition | Regelmäßiges Tetraeder |
|---|---|---|
| Radius/Kante-Verhältnis `q_R` | Umkugelradius `R` geteilt durch die kürzeste Kante `l_min` | `sqrt(6)/4`, ungefähr `0.6123724` |
| Seitenverhältnis `q_A` | Längste Kante `l_max` geteilt durch die kleinste Höhe `h_min` | `sqrt(3/2)`, ungefähr `1.224745` |
| Minimaler Diederwinkel | Kleinster Innenwinkel zwischen zwei Tetraederflächen | ungefähr `70.52878 degrees` |

Das **Radius/Kante-Verhältnis** steuert die Verfeinerung. Das
**Seitenverhältnis** ist eine ausgegebene Statistik. Eine Radius/Kante-Grenze
von `1.6` bedeutet daher keine Seitenverhältnis-Grenze von `1.6`.

Ist `A_i` der Flächeninhalt der Seite gegenüber der Ecke `i`,

```
h_i   = 3 * V / A_i
h_min = min( h_i )
q_A   = l_max / h_min
```

Der Umkugelmittelpunkt `o = a + r` ergibt sich aus

```
2 * [ u^T ] * r = [ u . u ]
    [ v^T ]       [ v . v ]
    [ w^T ]       [ w . w ]

R = |r|
q_R = R / l_min
```

Für einheitlich orientierte Flächennormalen `n_i` und `n_j` lässt sich der
innere Diederwinkel berechnen als

```
theta_ij = atan2( |n_i x n_j|, -n_i . n_j )
```

mit Umrechnung in Grad. Diese Form erhält kleine Winkel zuverlässiger als das
Subtrahieren nahezu gleicher Werte in einer Arkuskosinus-Berechnung.

Ein **Splitterelement** (Sliver) kann Kanten vergleichbarer Länge und trotzdem
ein Volumen von nahezu null haben. Kantenlängen oder das Radius/Kante-Verhältnis
allein genügen daher nicht als Qualitätsprüfung: Prüfen Sie auch die
Diederwinkel und die Anzahl der nahezu flachen Elemente.

### 1.3 Anfängliche Delaunay-Tetraedrisierung

`RDelaunayTetrahedralizer` geht von den Eingabepunkten aus. Er wählt ein nicht
entartetes Anfangstetraeder und fügt die übrigen Punkte mit einer inkrementellen
**Bowyer-Watson**-Konstruktion ein:

1. Den neuen Punkt in der aktuellen Tetraedrisierung lokalisieren.
2. Den zusammenhängenden Hohlraum der Tetraeder finden, deren Umkugeln ihn
   enthalten.
3. Diese Tetraeder entfernen.
4. Den neuen Punkt mit dem dreieckigen Rand des Hohlraums verbinden.
5. Nachbarschafts- und Eckenpositionsinformationen aktualisieren.

Eine Delaunay-Tetraedrisierung erfüllt die Bedingung der leeren Kugel: Die
offene Umkugel eines Tetraeders enthält keinen anderen Eingabepunkt. Das ist
eine nützliche Ausgangsanordnung, sie gibt aber weder jedes vorgeschriebene
Flächendreieck wieder, noch garantiert sie einen guten minimalen Diederwinkel.

Die Punkte werden vor dem Einfügen entlang einer raumfüllenden Kurve geordnet,
sodass aufeinanderfolgende Positionen meist nahe beieinander liegen. Beim
Einfügen erkannte doppelte Koordinaten werden einer vorhandenen aktiven Ecke
zugeordnet. Dies ist kein allgemeines Verschmelzen naher Knoten und keine
Flächenreparatur. Die direkten Ausgabedaten können unbenutzte doppelte
Eingabeeinträge enthalten, weil die Positionen der Eingabeknoten in der
Knotenliste erhalten bleiben.

Das Äußere der konvexen Hülle wird durch **Geistertetraeder** mit einer Ecke im
Unendlichen dargestellt. Sie liefern ein explizites Äußeres für die
Punktlokalisierung und die spätere Klassifizierung der Gebiete; sie werden nie
als finite Elemente exportiert.

### 1.4 Robuste Prädikate und geometrische Toleranz

Zwei Prädikate steuern die topologischen Entscheidungen:

| Prädikat | Entscheidung |
|---|---|
| `orient3d(a,b,c,d)` | Auf welcher Seite der Ebene durch drei Punkte der vierte Punkt liegt |
| `inSphere(a,b,c,d,p)` | Ob `p` innerhalb, außerhalb oder auf der Umkugel eines positiv orientierten Tetraeders liegt |

`RGeometricPredicates` wertet zunächst einen Gleitkommaausdruck mit einer
Fehlerschranke aus. Ein unsicheres Vorzeichen wird mit Gleitkommaentwicklungen
erneut ausgewertet. Exakt kosphärische Konfigurationen werden durch eine
deterministische symbolische Störung auf Grundlage der Punktreihenfolge
aufgelöst, nicht durch physisches Verschieben der Knoten.

Diese Prädikate sichern Vorzeichenentscheidungen ab. Koordinaten,
Umkugelmittelpunkte, Glättungspositionen und die meisten Qualitätswerte sind
weiterhin Gleitkommagrößen. Exakte Prädikate machen weder die gesamte
konstruierte Geometrie exakt noch jede Eingabe mit Zwangsbedingungen
wiederherstellbar.

Die dimensionslose **Koplanaritätstoleranz** hat eine andere Aufgabe.
Benachbarte Flächendreiecke mit gleicher Markierung können zu einer Facette
gehören, wenn ihre Normalen die Winkelprüfung erfüllen

```
|n_1 x n_2| <= tolerance * |n_1| * |n_2|
```

und die Dreiecke auf gegenüberliegenden Seiten ihrer gemeinsamen Kante liegen.
Das Netz verwendet außerdem skalierte Orientierungstoleranzen, um numerisch
flache Zellen nahe einer Ebene zu vermeiden. Die Option ist kein absoluter
Abstand zum Verschmelzen beliebiger naher Flächen oder zum Schließen von
Löchern.

### 1.5 Randwiederherstellung und ebene Facetten

Im anfänglichen Delaunay-Netz können vorgeschriebene Kanten oder Dreiecke
fehlen. Die Randwiederherstellung macht sie zu einem Teil des Tetraedernetzes.

Der Arbeitsrand enthält **Teilstrecken** und **Teilflächen**. Eine Teilstrecke
ist eine Kante, die nicht durch Kippen verschwinden darf: eine explizite Linie,
der Rand einer Flächengruppe, ein scharfes Merkmal oder eine andere Kante, die
Facetten trennt. Eine Teilfläche ist ein Dreieck der aktuellen
Randtriangulierung.

Benachbarte koplanare Dreiecke mit gleicher Markierung, die nicht durch eine
Teilstrecke getrennt sind, bilden eine **Facette**. Der Umriss der Facette ist
vorgeschrieben; ihre inneren Diagonalen dürfen sich ändern. Eine ebene Fläche
kann daher nach der Erzeugung eine andere Dreiecksanordnung haben, obwohl ihre
Form und Flächengruppe erhalten bleiben.

Fehlende Teilstrecken werden vor fehlenden Teilflächen behandelt. Die
Wiederherstellung kann:

- eine passende Diagonale oder eine geprüfte Triangulierung eines ebenen
  Bereichs übernehmen, die im Volumennetz bereits vorhanden ist;
- eine Strecke mit Zwangsbedingung teilen;
- einen Knoten auf einer Facette einfügen und deren lokale Flächentriangulierung
  ersetzen;
- eine erfolglose Platzierung im Umkugelmittelpunkt am Schwerpunkt eines
  Dreiecks wiederholen.

Der Ersatz eines ebenen Bereichs wird vor der Übernahme geprüft, einschließlich
Rand, Kanten mit Zwangsbedingung, Eckenmenge, Flächeninhalt, Orientierung und
Flächenmarkierung. So wird vermieden, dass eine bestimmte Wahl ebener Diagonalen
durch wiederholte Unterteilung erzwungen wird.

Ein eingefügter Punkt ersetzt einen Volumenhohlraum, dessen Rand von diesem
Punkt aus sichtbar ist. Wiederhergestellte Randteilflächen begrenzen Hohlräume,
sofern sie nicht selbst ausdrücklich ersetzt werden. Dadurch überschreitet die
Verfeinerung keine bereits wiederhergestellte Wand oder Materialgrenzfläche.

Die Wiederherstellung hat Sicherungen für Länge und Arbeitsaufwand. Der aktuelle
minimale Teilungsmaßstab beruht auf der Diagonale des Hüllquaders des Modells
`L_model`:

```
l_split = 1e-8 * L_model
```

Ein Merkmal mit Zwangsbedingung kann diese Grenze durch wiederholte Teilungen
erreichen, selbst wenn die ursprüngliche Fläche viel größere Dreiecke hat. Ein
Fehlschlag auf diesem Maßstab ist ein Fehlschlag der Wiederherstellung, kein
Beweis dafür, dass sich die Eingabedreiecke schneiden.

### 1.6 Entfernen des Äußeren und Klassifizierung der Gebiete

Nach der Wiederherstellung wirken Dreiecke im Nachbarschaftsgraphen der
Tetraeder als Barrieren. Die Klassifizierung breitet sich zuerst von den
Geistertetraedern aus, ohne diese Barrieren zu überschreiten. Alle dabei
erreichten endlichen Zellen liegen außerhalb des Gebiets und werden vom
exportierten Netz ausgeschlossen.

Jede verbleibende zusammenhängende Menge von Tetraedern wird zu einer
**Region**. Das erlaubt getrennte Körper und konforme innere
Materialgrenzflächen.

Eine eingeschlossene innere Schale ist nicht automatisch ein leerer Hohlraum.
Sie trennt eine weitere begrenzte Region ab, die ebenfalls vernetzt wird. Eine
mit dem Äußeren verbundene Durchgangsbohrung ist anders: Ihr leerer Raum ist von
außen erreichbar. `RTetraMeshData` hat keine explizite Lochvorgabe, mit der sich
eine beliebige abgeschlossene Region entfernen ließe. Prüfen Sie beim
Modellieren verschachtelter Schalen, welche Regionen erhalten geblieben sind.

### 1.7 Verfeinerung: Größe, Form und Verletzung

Bei aktivierter Option **Qualitätsnetz** stellt `RTetraMeshRefiner` nicht
akzeptable Zellen in eine Prioritätswarteschlange. Größenverletzungen werden vor
Formverletzungen behandelt.

Ein Tetraeder kann zur Verfeinerung markiert werden, wenn eines der aktiven
Kriterien nicht erfüllt ist:

```
V > V_max                          Kriterium des maximalen Volumens
R / l_min > q_max                  Radius/Kante-Kriterium
theta_min,free < theta_requested    Diederwinkel-Kriterium
R > 0.75 * h                       Kriterium der Netzgrößenfunktion
```

`h` ist das Mittel der positiven Netzgrößenwerte an den Eckknoten der Zelle.
Größen für neue Knoten werden aus vorhandenen Netzinformationen interpoliert.
Sind sowohl das maximale Volumen als auch eine Größenfunktion aktiv, können
beide eine Zelle als zu groß markieren.

Die Größenfunktion ist ein gewünschter lokaler Maßstab, kein Versprechen, dass
jede Kante zwischen der in der Oberfläche eingegebenen minimalen und maximalen
Kantenlänge liegt. Die eigentliche Zellprüfung verwendet den Umkugelradius. Zum
Vergleich: Ein regelmäßiges Tetraeder der Kantenlänge `a` hat

```
V = a^3 / (6 * sqrt(2))
R = sqrt(6) * a / 4

a = (6 * sqrt(2) * V)^(1/3)
```

Die Verfeinerung schlägt den Umkugelmittelpunkt vor. Würde sein Erreichen oder
Einfügen eine Kante oder Fläche mit Zwangsbedingung verletzen, wird stattdessen
die Teilung dieses Randmerkmals erwogen. Einfügungen unterliegen auch Prüfungen
des Mindestabstands und des Merkmalsschutzes. Auf akzeptierte Einfügungen folgt
eine lokale Reparatur, und neu entstandene schlechte Zellen kommen zurück in die
Warteschlange.

Ein Paar vorgeschriebener Flächen legt den Diederwinkel zwischen ihnen fest. Bei
der Prüfung des geforderten minimalen Diederwinkels trennt der Generator solche
**geometrisch gebundenen** Winkel von freien Winkeln. Eine Unterteilung kann
einen durch die Eingabefläche vorgegebenen Winkel nicht beseitigen, ohne diese
Fläche zu ändern.

Die Verfeinerung ist durch Durchläufe, Wiederholungsgrenzen, Mindestlängen,
Abstandssicherungen und Knotenbudgets begrenzt. Sie kann ein gültiges Netz
liefern, das Qualitäts- oder Größenziele noch verfehlt. Ob diese Ziele erreicht
wurden, zeigen die Warnung und die endgültigen Anzahlen, nicht allein der
erfolgreiche Abschluss.

### 1.8 Begrenzte lokale Optimierung

`RTetraMeshOptimizer` führt nach der Klassifizierung eine erste Reparatur aus.
Bei aktivierter Qualitätsvernetzung führt er nach der Verfeinerung auch eine
abschließende Optimierung aus. Reparaturen sind lokale Operationen, darunter das
Kippen von Flächen und Kanten, das Verlegen geeigneter hinzugefügter innerer
Ecken und begrenzte Versuche, bei schwierigen Zellen einen Netzbereich zu
ersetzen oder einen Punkt zu platzieren.

Der Optimierer prüft vorgeschlagene Ersetzungen auf positives Volumen,
Konnektivität, Konsistenz der Regionen, vorgeschriebene Flächen und Kanten sowie
auf akzeptable Qualität. Randecken werden beim Glätten nicht von ihrer Fläche
weg verschoben. Ursprüngliche Eingabeecken kommen für das Verlegen hinzugefügter
innerer Ecken nicht infrage.

Die Qualitätsbewertung umfasst das mittlere Verhältnis

```
q_mean = 12 * (3 * V)^(2/3) / sum( l_ij^2 über die sechs Kanten )
```

das für ein regelmäßiges Tetraeder `1` beträgt und gegen `0` geht, wenn die
Zelle flach wird. Es wird zusammen mit dem Radius/Kante-Verhältnis und den
Diederwinkeln nach phasenspezifischen Annahmeregeln betrachtet.

Ein globales Optimum oder ein Abbruch erst bei perfekter Qualität wird nicht
zugesichert. Geordnete Durchläufe, Besuche von Netzbereichen und
Platzierungsversuche haben endliche Budgets. Eine Meldung über ein erreichtes
Warteschlangenbudget beschreibt eine Arbeitsgrenze; sie bedeutet weder ein
ungültiges Element noch eine fehlgeschlagene Randwiederherstellung.

### 1.9 Lineare und quadratische Ausgabe

Das geometrische Netz wird mit Vier-Knoten-Tetraedern erzeugt. Für die Ausgabe
**Quadratisch (zweite Ordnung)** wird anschließend in der Mitte jeder
eindeutigen Kante ein Knoten hinzugefügt, den alle an dieser Kante liegenden
Elemente teilen:

| Entität | Linear | Quadratisch |
|---|---|---|
| Kante | 2 Eckknoten | 2 Eckknoten und 1 Kantenmittelknoten |
| Dreieck | 3 Eckknoten | 3 Eckknoten und 3 Kantenmittelknoten |
| Tetraeder | 4 Eckknoten | 4 Eckknoten und 6 Kantenmittelknoten |

Für die baryzentrischen Koordinaten des Tetraeders `L_0` bis `L_3` lauten die
quadratischen Standardformfunktionen zu diesen Knoten

```
N_i  = L_i * (2 * L_i - 1)     Ecke i
N_ij = 4 * L_i * L_j           Kante i-j
```

Die Kantenmittelknoten bleiben auf geraden Kanten. Die Wahl der zweiten Ordnung
projiziert keinen facettierten Rand auf eine gekrümmte CAD-Fläche, verbessert
nicht die zugrunde liegenden linearen Zellformen und führt keinen weiteren
Verfeinerungsdurchlauf aus. Die Qualitätsstatistik verwendet die Geometrie der
Eckknoten; die hinzugefügten Kantenmittelknoten werden getrennt gezählt.

Die quadratische Ausgabe bedeutet auch nicht, dass jeder Physiklöser diese
Elementtypen unterstützt. Sehen Sie im jeweiligen Problemhandbuch nach, bevor
Sie die Ordnung für eine Analyse wählen.

### 1.10 Rekonstruktion und Übertragung von Ergebnissen

**Netz rekonstruieren (vorhandene Knoten wiederverwenden)** liefert vorhandene
Tetraeder als zusätzliche Information über Regionen und ihre Grenzflächen.
Flächen, die unterschiedliche Markierungen von Quellvolumen trennen, werden auch
dann wiederhergestellt, wenn das Modell dort keine expliziten Flächendreiecke
hat.

Die Rekonstruktion beginnt dennoch mit einer neuen Tetraedrisierung der
Eingabe-Eckknoten. Sie behält nicht jedes alte Element, jede alte Fläche oder
die alten Elementnummern. Ausgaberegionen werden den Markierungen der
Quellvolumen durch Abtasten der Quelltetraeder zugeordnet. Prüfen Sie nach einer
komplexen Neuvernetzung die Zuordnung der Regionen und Materialien.

Auf Anwendungsebene wird eine Eingabe zweiter Ordnung vor der Erzeugung auf die
Geometrie der Eckknoten reduziert. Wird eine Ausgabe zweiter Ordnung verlangt,
entstehen neue Kantenmittelknoten. Bei direktem Aufruf der Bibliothek muss sich
der Aufrufer selbst um die entsprechende Umwandlung der Eingabe kümmern.

**Berechnete Ergebnisse beibehalten** übernimmt `RMeshResultsInterpolator` in
`range-model-lib`. Knotenvariablen werden durch Elementinterpolation übertragen;
Elementvariablen übernehmen Werte von lokalisierten Quellelementen der passenden
Art. Liegt die neue Position außerhalb des alten Netzes, kann die Information
des nächstgelegenen Elements verwendet werden.

Diese Übertragung ist keine neue Lösung und keine konservative Projektion von
Masse, Energie oder Kräften. Prüfen Sie Bilanzen und lösen Sie erneut, bevor Sie
Ergebnisse auf dem neuen Netz übernehmen.

---

## 2. Grafische Benutzeroberfläche

Öffnen Sie `Geometrie` -> `Volumen` -> `Tetraedernetz erzeugen`, um **3D-Netz
erzeugen** anzuzeigen. Die kürzere Beschreibung der Aktion finden Sie unter
[Tetraedernetz
erzeugen](../../actions/de/action_geometry-volume_generate_tetrahedra.md).

Zum Erzeugen der Geometrie ist weder ein Material noch ein Problemtyp
erforderlich. Sie werden erst später für die Analyse benötigt, die sie
verwendet.

### 2.1 Ordnung und Geometrieprüfungen

| Bedienelement | Bedeutung für den Range-Generator |
|---|---|
| Elementordnung | Lineare oder quadratische Ausgabe; die Ordnung eines vorhandenen Volumennetzes ist vorausgewählt |
| Flächenintegrität prüfen | Versuch, Überschneidungen vor der Erzeugung zu teilen; bei einem Modell ohne Volumen standardmäßig aktiviert |
| Netz rekonstruieren (vorhandene Knoten wiederverwenden) | Vorhandene Tetraederregionen und Grenzflächen verwenden; verfügbar, wenn bereits Volumen vorhanden sind |
| Berechnete Ergebnisse beibehalten | Vorhandene Variablen auf das neue Netz interpolieren; verfügbar, wenn Variablen vorhanden sind |

Die Anwendung vernetzt eine Arbeitskopie. Das erzeugte Modell wird nach
erfolgreicher Erzeugung und Konsolidierung in die Sitzung zurückgelegt. Die
Modellversion vor der Erzeugung wird vom Vernetzungsauftrag der Anwendung
gespeichert.

Die Verarbeitung der Flächenintegrität ersetzt nicht die Prüfung der Geometrie.
Auch eine Fläche ohne Überschneidungen kann eine Lücke, einen hängenden Knoten,
unpassende Grenzflächen oder Merkmale haben, die die Wiederherstellung nicht
auflösen kann.

### 2.2 Qualitätseinstellungen

| Bedienelement | Bedeutung |
|---|---|
| Qualitätsnetz | Aktiviert die Größen-/Qualitätsverfeinerung und die abschließende Optimierung; Randwiederherstellung und erste Reparatur erfolgen auch bei ausgeschalteter Option |
| Maximales Elementvolumen | Eine positive geforderte Volumenobergrenze; `0` deaktiviert dieses einzelne Kriterium |
| Netzgrößenfunktion erzeugen | Erstellt aus einer vorhandenen Ergebnisvariablen einen räumlich veränderlichen gewünschten Maßstab |
| Quellvariable | Das Ergebnis, dessen räumlicher Gradient das Größenfeld steuert, einschließlich Richtungsänderungen von Vektorergebnissen |
| Minimale Kantenlänge | Unterer gewünschter Wert des Größenfelds, Stellen mit starker Änderung zugeordnet |
| Maximale Kantenlänge | Oberer gewünschter Wert des Größenfelds, Stellen mit geringer Änderung zugeordnet |

Die Einstellungen des Größenfelds erfordern eine vorhandene Variable und werden
nur verwendet, wenn sowohl **Qualitätsnetz** als auch **Netzgrößenfunktion
erzeugen** aktiviert sind. Die Größenfunktion entsteht nicht einfach durch
erneutes Öffnen des Dialogs: Sie ist eine ausdrückliche Option. Wählen Sie
positive Längen, wobei das Minimum nicht größer als das Maximum sein darf. Das
Größenfeld folgt der **Änderung pro Längeneinheit**, nicht dem Wert oder Betrag
des ausgewählten Ergebnisses. Für jedes Element ist der Indikator die größte
paarweise Richtungsänderung

```
g_element = max( |u_j - u_i| / |x_j - x_i| )
```

wobei der Zähler bei Vektorergebnissen die euklidische Norm der
Komponentendifferenzen ist. Ein Geschwindigkeitsfeld, das die Richtung ändert,
kann daher auch bei konstantem Geschwindigkeitsbetrag eine Verfeinerung
anfordern. Elementergebnisse werden zuerst auf die Knoten interpoliert. Jeder
Knoten erhält den größten Indikator seiner angrenzenden Elemente.

Gradienten von null und Gradienten, die höchstens das `0.001`-fache des
stärksten Gradienten betragen, verwenden **Maximale Kantenlänge**. Differenzen
in der Größenordnung des Gleitkomma-Rundungsfehlers werden ignoriert. Stärkere
Gradienten verringern die geforderte Größe in Richtung **Minimale Kantenlänge**;
der Dialog erreicht die Sättigung bei der Hälfte des stärksten Gradienten. Der
Vergleich ist relativ innerhalb des ausgewählten Felds, kein absoluter
Schwellenwert in Einheiten der Temperatur, des Drucks oder einer anderen
Variablen. Ein gleichmäßiger Gradient ungleich null fordert eine gleichmäßige
Größe. Ein konstantes Feld fordert überall die größte Größe.

Das Größenfeld entfernt keine vorhandenen Knoten und deaktiviert keine anderen
Verfeinerungskriterien. Damit eine kleine globale Volumengrenze in flachen
Bereichen keine Verfeinerung erzwingt, setzen Sie **Maximales Elementvolumen**
auf `0` oder wählen Sie eine passend grobe Grenze, und setzen Sie **Maximale
Kantenlänge** auf den gewünschten groben Maßstab. Anforderungen an die
Elementqualität und die Randwiederherstellung können weiterhin eine lokale
Verfeinerung erfordern.

Zu den aktuellen Standardwerten der Anwendung gehören eine Radius/Kante-Grenze
von `1.6`, ein maximales Volumen von `0.1 m^3`, lineare Elemente und aktivierte
Qualitätsvernetzung. Die Anwendung übergibt dem Range-Generator einen Zielwert
von **10 Grad** für den minimalen Diederwinkel. Radius/Kante-Verhältnis,
Diederwinkelziel, Toleranz und Knotenbudget der Bibliothek haben in diesem
Dialog keine eigenen Bedienelemente. Abschnitt 6 unterscheidet die direkten
Standardwerte der Bibliothek von den Einstellungen der Anwendung.

### 2.3 Einheiten und Modellmaßstab

Die Anwendung bezeichnet das Volumen in `m^3` und die Längen des Größenfelds in
`m`. Stellen Sie sicher, dass die importierten Koordinaten den beabsichtigten
Maßstab verwenden, bevor Sie einen der Werte festlegen. Ein tausendfach zu groß
importiertes Modell hat milliardenfach zu große Volumen.

Die Bibliothek allein legt kein Einheitensystem fest. Verwenden ihre Koordinaten
die Längeneinheit `U`, so verwenden Netzgrößen `U` und Volumengrenzen `U^3`.
Winkel sind in Grad angegeben, Formverhältnisse sind dimensionslos.

Bei annähernd gleichmäßiger dreidimensionaler Verfeinerung kann eine Halbierung
des Längenmaßstabs etwa achtmal so viele Zellen erfordern. Randdetails,
Qualitätsreparaturen und Zwangsbedingungen können diese Schätzung erheblich
verändern.

---

## 3. Tutorial - einen Einheitswürfel vernetzen

Dieses Beispiel trennt Netzprüfungen von jeder physikalischen Lösung. Verwenden
Sie einen reinen Flächenwürfel von `(0,0,0)` bis `(1,1,1)` in Metern mit sechs
geschlossenen Seiten. Eine triangulierte Version hat acht Ecken und zwölf
Dreiecke. Abschnitt 6.2 enthält ein vollständiges Bibliotheksbeispiel für genau
diese Geometrie.

Die analytischen Kontrollwerte sind

```
Gebietsvolumen = 1 m^3
Außenfläche    = 6 m^2
```

### Schritt 1 - die Fläche prüfen

Erstellen oder importieren Sie den geschlossenen Würfel, bestätigen Sie seine
Abmessungen und prüfen Sie auf offene Kanten, doppelte Flächen und inkonsistente
Konnektivität. Eine Fläche, die in der Ansicht nur geschlossen aussieht, kann an
scheinbar derselben Position trotzdem verschiedene Knoten enthalten.

Speichern Sie das Modell, bevor Sie sein Netz ändern. Behalten Sie
Flächengruppen bei, wenn einzelne Seiten später unterschiedliche Randbedingungen
erhalten sollen.

### Schritt 2 - den Generator und eine mäßige Größe wählen

Öffnen Sie **3D-Netz erzeugen** und stellen Sie ein:

| Einstellung | Wert |
|---|---|
| Netzgenerator | Range |
| Elementordnung | Linear (erste Ordnung) |
| Flächenintegrität prüfen | Ein |
| Netz rekonstruieren (vorhandene Knoten wiederverwenden) | Aus bei diesem reinen Flächenmodell |
| Berechnete Ergebnisse beibehalten | Aus; das Beispiel hat keine Lösungsvariablen |
| Qualitätsnetz | Ein |
| Maximales Elementvolumen | `0.01 m^3` |
| Netzgrößenfunktion erzeugen | Aus |

Klicken Sie auf **OK**. Der Generator stellt die Fläche wieder her,
klassifiziert das eingeschlossene Gebiet, verfeinert die Zellen und optimiert
das Netz.

### Schritt 3 - das Ergebnis vor dem Lösen lesen

Vergewissern Sie sich, dass ein Volumen entstanden ist und keine ungültigen
Elemente gemeldet wurden. Die Summe der Tetraedervolumen sollte `1 m^3`
betragen, und die Außenfläche sollte im Rahmen der numerischen Genauigkeit bei
`6 m^2` bleiben.

Erfüllt jedes Element `V <= 0.01 m^3`, sind mindestens 100 Tetraeder nötig, um
diesen Würfel zu füllen. Das ist eine untere Schranke, keine Vorhersage der
genauen Zellenzahl: Formkriterien können mehr Zellen erfordern, und eine Warnung
kann auf ein verfehltes Größenziel hinweisen.

Prüfen Sie die Qualitätsbereiche, Histogramme und Warnungszähler. Die Meldung,
dass die Erzeugung erfolgreich beendet wurde, ersetzt die Prüfung dieser Werte
nicht.

### Schritt 4 - verfeinern und vergleichen

Wiederholen Sie den Vorgang mit `Maximales Elementvolumen = 0.00125 m^3` und
bewahren Sie eine Kopie des ersten Netzes auf. Damit wird das Volumenziel durch
acht geteilt und der Längenmaßstab des regelmäßigen Tetraeders ungefähr
halbiert.

Beide Netze sollten denselben Würfel darstellen und seine Flächengruppen
behalten. Ihre Knotenzahlen, Elementzahlen und inneren Diagonalen müssen in
keinem festen Verhältnis stehen. Ist ein physikalisches Problem zugewiesen,
vergleichen Sie auf beiden Netzen auch ein geeignetes Ergebnis; geometrische
Gültigkeit allein weist keine Konvergenz der Lösung nach.

### Schritt 5 - die quadratische Ausgabe vergleichen

Erzeugen Sie das erste Netz erneut mit der Auswahl **Quadratisch (zweite
Ordnung)**. Bei sonst gleichen Erzeugungseinstellungen fügt die abschließende
Umwandlung der linearen Topologie gemeinsame Kantenmittelknoten hinzu. Sie
verbessert nicht die Qualitätsmaße der Eckknoten. Prüfen Sie die getrennt
angegebene Anzahl der Kantenmittelknoten und vergewissern Sie sich vor dem
Start, dass der gewählte Physiklöser quadratische Elemente akzeptiert.

---

## 4. Ein Netz prüfen

### 4.1 Geometrie, Topologie und Gruppen

Prüfen Sie Folgendes, bevor Sie sich auf ein erzeugtes Netz verlassen:

- Die erwarteten Regionen sind vorhanden; keine eingeschlossene Region wurde
  fälschlich für einen Hohlraum gehalten.
- Innere Grenzflächen trennen die beabsichtigten Volumengruppen.
- Der Flächeninhalt der Außenfläche und das gesamte eingeschlossene Volumen
  stimmen mit dem beabsichtigten Modell überein.
- Flächen-, Linien- und Punktmarkierungen entsprechen weiterhin den
  beabsichtigten Gruppen und Bedingungen der Anwendung.
- Die Anzahl ungültiger Elemente ist null, und jedes exportierte Tetraeder hat
  ein positives vorzeichenbehaftetes Volumen.

In einem geschlossenen Netz gehört eine äußere Dreiecksfläche zu einem
Tetraeder. Eine gewöhnliche innere Fläche gehört zu zwei Tetraedern. Bei `T`
Tetraedern und `F_ext` Außenflächen erfüllt die Anzahl der eindeutigen
Dreiecksflächen

```
F = (4 * T + F_ext) / 2
```

für ein konformes mannigfaltiges Tetraedernetz. Auch Dreiecke innerer
Materialgrenzflächen werden von zwei Tetraedern geteilt; sie sind keine
Außenflächen.

### 4.2 Statistik und Grundgesamtheiten der Histogramme

Die ausführliche Erzeugung gibt ausgerichtete Tabellen im Range-Stil mit den
Eingabe- und Ausgabeanzahlen, Qualitätsminima und -maxima sowie Histogrammen
aus.

| Tabelle oder Feld | Interpretation |
|---|---|
| Eingabeknoten und Flächendreiecke | Die dem Generator übergebenen Daten, vor dem Hinzufügen von Knoten |
| Eingabekanten mit Zwangsbedingung | Explizite und aus der Geometrie abgeleitete Strecken nach der Randinitialisierung; nicht nur die ursprünglich gezeichneten Linienelemente |
| Lochvorgaben | Null, da der Eingabetyp keine explizite Liste von Lochvorgaben hat |
| Erzeugte Knoten | Eckknoten und bei quadratischer Ausgabe die zusätzlichen Kantenmittelknoten |
| Flächen des Außenrands | Flächen, die nur an ein exportiertes Tetraeder grenzen |
| Flächen auf Eingabefacetten | Wiederhergestellte Rand- und Grenzflächendreiecke |
| Hinzugefügte Knoten auf Facetten/Strecken/im Inneren | Wo Steinerknoten eingefügt wurden |
| Kantenmittelknoten | Durch die abschließende quadratische Umwandlung hinzugefügte Knoten, getrennt von der Verfeinerung |
| Minimale Eingabewinkel | Winkel in den ursprünglichen Eingabedreiecken und zwischen angrenzenden Eingabefacetten, nicht Winkel der Ausgabezellen |

Das Histogramm des Seitenverhältnisses hat **eine Stichprobe pro gültigem
Tetraeder**. Histogramme der Flächenwinkel haben **zwölf Stichproben pro
gültigem Tetraeder**, drei für jede seiner vier Flächen. Histogramme der
Diederwinkel haben **sechs Stichproben pro gültigem Tetraeder**. Eine innere
Fläche trägt über beide angrenzenden Zellen bei; das Histogramm der
Flächenwinkel ist kein Histogramm eindeutiger Randdreiecke.

Die Klassen der Histogramme sind:

- Seitenverhältnis: Schwellen `1.5, 2, 2.5, 3, 4, 6, 10, 15, 25, 50, 100`,
  danach die nach oben offene Klasse. Ein exakter Schwellenwert zählt zur
  unteren Klasse.
- Flächenwinkel: Klassen von zehn Grad von `0` bis `180 degrees`.
- Diederwinkel: `0-5`, `5-10`, Klassen von zehn Grad bis `70-80`, `80-110`,
  Klassen von zehn Grad bis `160-170`, danach `170-175` und `175-180 degrees`.

Ungültige Zellen werden getrennt gezählt und von der Berechnung der Bereiche und
Histogramme ausgeschlossen. Eine niedrige Anzahl im Histogramm darf eine Anzahl
ungültiger Elemente ungleich null nicht verdecken.

### 4.3 Qualitätswarnungen

Die abschließende Übersicht der Zwangsbedingungen ist aussagekräftiger als ein
einzelner minimaler Winkel:

| Zähler | Bedeutung |
|---|---|
| Radius/Kante | Zellen, die das aktive Radius/Kante-Ziel überschreiten |
| Diederwinkel | Zellen mit einem Winkel unter dem Ziel, der nicht zwischen zwei vorgeschriebenen Flächen liegt |
| Volumen/Größe | Zellen, die das aktive Volumenkriterium oder das Kriterium aus Umkugelradius und Größenfunktion nicht erfüllen |
| Nahezu flach | Zellen mit `6*V/l_max^3 < 1e-12` |
| Ungültig | Zellen mit ungültiger Konnektivität, nicht positivem oder nicht endlichem Volumen |
| Geometrisch gebundene Winkel | Zellen mit einem Winkel unter dem Ziel zwischen vorgeschriebenen Flächen |

Der Radius/Kante-Wert `p95` ist das empirische 95. Perzentil der
Radius/Kante-Werte der Zellen. Er ist kein Perzentil des Seitenverhältnisses.
Prüfen Sie sowohl die Verteilung als auch ihre schlechtesten Zellen; ein gutes
Perzentil kann neben einigen sehr schlechten Elementen bestehen.

Der Bericht über Winkel unter einem Grad unterscheidet innere/freie Flächenpaare
und vorgeschriebene Flächenpaare. Eine Zelle kann in beiden Kategorien
vorkommen, daher dürfen diese Anzahlen nicht einfach wie disjunkte Mengen
addiert werden.

Die **Splitterelement-Warnung** der Anwendung ist eine weitere, getrennte
Prüfung auf Grundlage von Knotenabstandsverhältnissen. Sie kann sowohl Flächen-
als auch Volumenelemente melden. Sie ist nicht identisch mit der Prüfung des
minimalen Diederwinkels oder der nahezu flachen Elemente im Generator.

### 4.4 Fortschritt, Profiling und Diagnoseexport

Die Fortschrittsbezeichnungen unterscheiden Vorbereitung, Randwiederherstellung,
Verfeinerung, Reparatur, Optimierung, quadratische Umwandlung und Diagnose.
Prozentwerte beschreiben die aktuell gemessene Arbeitsliste, nicht einen Anteil
der gesamten Laufzeit oder eine Schätzung der Restzeit. Adaptive Arbeit kann
zunehmen, wenn eine Teilung weitere Zellen erzeugt.

Das Protokoll enthält auch Phasenzeiten und Arbeitszähler wie
Qualitätsauswertungen, Cache-Treffer, Suchen in Eckenumgebungen, Besuche von
Netzbereichen und erreichte Budgets. Sie helfen zu erkennen, ob ein langer Lauf
seine Zeit mit der Wiederherstellung der Geometrie, dem Hinzufügen von Knoten
oder Versuchen lokaler Qualitätsreparaturen verbringt.

Beim direkten Aufruf der Bibliothek lässt sich mit `qualityReportPath` ein
JSON-Diagnosebericht anfordern. Er enthält die Qualitätsübersicht und bis zu 50
der schlechtesten Zellen, ihre Nachbarn, Zwangsbedingungen und Informationen zu
Reparaturversuchen. Diese Option hat im Dialog **3D-Netz erzeugen** kein eigenes
Bedienelement.

### 4.5 Netzkonvergenz eines physikalischen Ergebnisses

Ein geometrisch gültiges Netz ist notwendig, garantiert aber keine genaue
Finite-Elemente-Lösung. Wiederholen Sie eine Analyse auf einem feineren Netz und
vergleichen Sie die Größe, auf die es ankommt: eine Verschiebung, einen
Wärmestrom, einen Druckverlust, eine Reaktionskraft oder eine andere relevante
Größe.

Eine ergebnisgesteuerte Größenfunktion verwendet Unterschiede in einer
vorhandenen Variablen, um mehr Detail anzufordern. Sie ist kein zertifizierter
Fehlerschätzer. Alte Ergebnisse ohne erneutes Lösen auf ein feineres Netz zu
interpolieren, ist keine Konvergenzstudie.

---

## 5. Einschränkungen und Fehlerbehebung

### 5.1 Geometrische und numerische Einschränkungen

- **Nur stückweise ebene Geometrie.** Die Flächenverfeinerung folgt der
  gelieferten Triangulierung. Die CAD-Krümmung wird weder aus einer STL-Datei
  noch durch das Einfügen von Mittelknoten wiedergewonnen.
- **Konforme Eingabe ist erforderlich.** Die Bibliothek führt keine beliebige
  CAD-Reparatur, booleschen Vereinigungen, Lückenschließung oder Reparatur von
  Überschneidungen aus. Die Vorverarbeitung in der Anwendung ist ein getrennter,
  begrenzter Versuch, die Eingabe zu verbessern.
- **Keine expliziten Lochvorgaben.** Jede begrenzte Region, die nach der
  Klassifizierung des Äußeren übrig bleibt, wird vernetzt. Verschachtelte
  Schalen allein fordern keinen leeren abgeschlossenen Hohlraum an.
- **Keine allgemeine Qualitätsgarantie.** Spitze Winkel, schmale Merkmale und
  geschützte Zwangsbedingungen können verhindern, dass die geforderten
  Radius/Kante-, Winkel- oder Größenziele erreicht werden.
- **Begrenzte Arbeit.** Knoten-, Durchlauf-, Abstands- und Bereichsgrenzen
  verhindern endlose Reparaturen; sie können Qualitätsverletzungen zurücklassen
  oder die Randwiederherstellung mit einem Fehler beenden.
- **Tetraeder-Volumennetze.** Der Generator erzeugt keine Hexaedergitter,
  Prismengrenzschichten, gewichteten Delaunay-Netze oder Netze mit
  richtungsabhängig anisotropem Größenfeld.
- **Die Rekonstruktion ändert die Konnektivität.** Sie behält die Geometrie der
  Eingabe-Eckknoten und verwendet alte Regionen, verspricht aber nicht, alte
  Elementnummern oder jede alte Diagonale zu erhalten.
- **Die Ergebnisübertragung muss überprüft werden.** Interpolation ist weder
  eine konservative Neuabbildung noch eine Gleichgewichtslösung.

### 5.2 Häufige Ergebnisse deuten

| Ergebnis | Prüfung oder nächster Schritt |
|---|---|
| Dreiecke umschließen kein Volumen | Lücken, nicht verbundene Nähte und fehlende Flächen prüfen; eine optisch geschlossene Schale kann topologisch offen sein |
| Eine Randkante oder ein Dreieck kann nicht geteilt werden | Den angegebenen Ablehnungsgrund, Knotenkennungen, genaue Koordinaten und den minimalen Teilungsmaßstab lesen; die Stelle untersuchen, bevor Toleranzen geändert werden |
| Keine Dreiecksüberschneidungen gefunden, aber die Wiederherstellung schlägt fehl | Konformität, Merkmalsgröße und numerische Grenzen der Wiederherstellung prüfen; die Überschneidungsprüfung ist kein vollständiger Test der Vernetzbarkeit |
| Sicherungen der Verfeinerung haben Einfügungen abgelehnt | Schmale Merkmale und gebundene Winkel prüfen; weitere Einfügungen zu erzwingen ist nicht automatisch die richtige Abhilfe |
| Warteschlangen- oder Knotenbudget erreicht | Prüfen, welche Ziele unerfüllt bleiben und ob mehr Arbeit oder eine Geometrieänderung gerechtfertigt ist |
| Unerwartete zusätzliche Region in einer Schale | Den Unterschied zwischen einer eingeschlossenen Materialregion und einem gewünschten Hohlraum prüfen |
| Mehr Knoten, obwohl nur die Elementordnung geändert wurde | Die Anzahl der Kantenmittelknoten prüfen; die quadratische Umwandlung fügt Interpolationsknoten ohne weiteren linearen Verfeinerungsdurchlauf hinzu |
| Ergebnisse auf dem neuen Netz ändern sich nach erneutem Lösen | Interpolationsfehler, Diskretisierungsfehler und Konvergenz der physikalischen Lösung getrennt vergleichen |

Erhöhen Sie die Koplanaritätstoleranz nicht blind, nur damit ein fehlschlagender
Fall durchläuft. Sie ändert geometrische Klassifizierungen und kann Unterschiede
verwischen, die das Modell braucht. Ebenso kann allein das Verkleinern des
minimalen Teilungsmaßstabs wiederholte Unterteilungen verlängern, ohne die
fehlende Zwangsbedingung wiederherzustellen.

---

## 6. Bibliotheksschnittstelle

### 6.1 Klassen, Standardwerte und Geltungsbereich der Optionen

`range-element-lib` hängt von `range-base-lib` und Qt ab und arbeitet mit
einfachen Netzdaten. Sie hängt nicht von `RModel` oder der Sitzung der Anwendung
ab. Die Umwandlung in ein Anwendungsmodell und zurück gehört zu
`RModelTetraMesh` in `range-model-lib`.

| Klasse | Aufgabe |
|---|---|
| `RTetraMesher` | Vollständiger Erzeugungsablauf |
| `RTetraMeshData` | Knoten, Kanten, Dreiecke, Tetraeder, Markierungen und Nachbarn |
| `RTetraMeshOptions` | Einstellungen für Erzeugung, Verfeinerung und Ausgabe |
| `RGeometricPredicates` | Robuste Vorzeichen für Orientierung und Kugellage |
| `RDelaunayTetrahedralizer` | Anfängliche Tetraedrisierung der Punkte |
| `RTetraMesh` | Punktlokalisierung, Hohlräume, Konnektivität und lokale Ersetzungen |
| `RBoundaryRecovery` | Vorgeschriebene Strecken/Facetten und Klassifizierung der Regionen |
| `RTetraMeshRefiner` | Größen-/Formverfeinerung und Einfügesicherungen |
| `RTetraMeshOptimizer` | Begrenzte Reparatur und Qualitätsverbesserung |
| `RTetraMeshQuality` | Qualitätsbewertung und Diagnose der Zwangsbedingungen |
| `RTetraMeshStatistics` | Anzahlen, Bereiche und Histogramme für den ausführlichen Bericht |

Dies sind **direkte Standardwerte der Bibliothek**, keine Kopie aller
Anwendungseinstellungen:

| Setter von `RTetraMeshOptions` | Standardwert | Bedeutung |
|---|---|---|
| `setVerbose(bool)` | `false` | Ausführliche Statistik und Profiling-Ausgabe |
| `setReconstruct(bool)` | `false` | Quelltetraeder für Regionen/Grenzflächen verwenden |
| `setQualityMesh(bool)` | `true` | Verfeinerung und abschließende Optimierung |
| `setRadiusEdgeRatio(double)` | `2.0` | Maximal gefordertes `R/l_min`; ein nicht positiver Wert deaktiviert diese Verfeinerungsprüfung |
| `setMinDihedralAngle(double)` | `0 degrees` | Explizites Verfeinerungsziel für den minimalen Winkel; positive Werte aktivieren es |
| `setVolumeConstraint(double)` | `0` | Ziel für das maximale Volumen; positive Werte aktivieren es |
| `setUseSizeFunction(bool)` | `false` | An Eingabeknoten angegebene positive Größen verwenden |
| `setTolerance(double)` | `1e-8` | Relative Koplanaritätstoleranz |
| `setMaxSteinerNodes(unsigned int)` | `0` | Das interne Standardbudget verwenden, derzeit 5.000.000 hinzugefügte Knoten |
| `setElementOrder(int)` | `1` | Lineare Ausgabe; `2` fordert die Umwandlung mit Kantenmittelknoten an |
| `setQualityReportPath(string)` | leer | Optionale JSON-Diagnosedatei |

Knotengrenzen steuern den Arbeitsaufwand, nicht die genaue endgültige
Knotenzahl. Eine Randteilung kann mehr als eine Einfügung erfordern, bevor eine
Verfeinerungsgrenze erneut geprüft wird; auch Wiederherstellung und Optimierung
haben eigene Regeln zur Arbeitsbegrenzung. Quadratische Kantenmittelknoten
werden erst danach hinzugefügt und zählen nicht zum Steiner-Verfeinerungsbudget.
Die anfängliche Randwiederherstellung hat eine eigene Sicherung, derzeit den
kleineren Wert aus Knotenbudget und `100*N_input + 100000` hinzugefügten Knoten.

### 6.2 Beispiel - den Einheitswürfel erzeugen und prüfen

Das folgende C++-Beispiel verwendet dieselben Einstellungen wie das erste Netz
des Tutorials. Header und Link-Abhängigkeiten liefert das CMake-Ziel
`range-element-lib`. Eine größere Anwendung sollte bei fehlgeschlagener
Erzeugung auch `RError` behandeln.

```cpp
#include <cmath>
#include <iostream>
#include <rel_tetra_mesher.h>

int main()
{
    RTetraMeshData input, output;
    const double nodes[8][3] = {
        {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
        {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
    };
    const int triangles[12][3] = {
        {0,2,1}, {0,3,2}, {4,5,6}, {4,6,7},
        {0,1,5}, {0,5,4}, {1,2,6}, {1,6,5},
        {2,3,7}, {2,7,6}, {3,0,4}, {3,4,7}
    };
    for (const auto &node : nodes)
    {
        input.addNode(node[0], node[1], node[2]);
    }
    for (const auto &triangle : triangles)
    {
        input.addTriangle(triangle[0], triangle[1], triangle[2], 0);
    }

    RTetraMeshOptions options;
    options.setVerbose(true);
    options.setQualityMesh(true);
    options.setRadiusEdgeRatio(1.6);
    options.setMinDihedralAngle(10.0);
    options.setVolumeConstraint(0.01);
    options.setTolerance(1e-10);
    options.setElementOrder(1);
    RTetraMesher::generate(input, options, output);

    double totalVolume = 0.0;
    for (size_t i = 0; i < output.getTetrahedra().size(); i++)
    {
        const double volume = output.findTetrahedronVolume(int(i));
        if (!(volume > 0.0) || !std::isfinite(volume))
        {
            return 1;
        }
        totalVolume += volume;
    }
    std::cout << "Tetrahedra: " << output.getTetrahedra().size()
              << ", total volume: " << totalVolume << '\n';
    return std::fabs(totalVolume - 1.0) < 1e-10 ? 0 : 1;
}
```

Die exportierten Tetraeder tragen Regionsmarkierungen und Nachbarindizes. Ein
fehlender Nachbar ist `RTetraMeshData::noTetrahedron`. Prüfen Sie die erzeugten
Regionsmarkierungen, statt sich auf eine bestimmte Zellenreihenfolge oder eine
genaue Tetraederzahl zu verlassen.

Bei quadratischen Daten bleibt die Eckenkonnektivität in `nodeIDs`; die
zusätzlichen Indizes stehen in `midNodeIDs` oder bei einer Kante in `midNodeID`.
Die Kantenreihenfolge des Tetraeders ist `0-1, 1-2, 2-0, 0-3, 1-3, 2-3`, die des
Dreiecks `0-1, 1-2, 2-0`. Kantenmittelknoten folgen in der Ausgabe-Knotenliste
auf die Eingabe- und Steinerknoten.

Wer beim direkten Aufruf quadratische Daten rekonstruiert, muss zuerst eine
passende lineare Beschreibung mit Eckknoten liefern. Der Wrapper der Anwendung
führt diese Umwandlung aus; jeden Mittelknoten als neue unabhängige Ecke zu
übergeben, ist eine andere Vernetzungseingabe.
