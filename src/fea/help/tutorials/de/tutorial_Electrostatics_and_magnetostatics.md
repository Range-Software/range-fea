# Elektrostatik und Magnetostatik

Dieses Tutorial zeigt den vollständigen Ablauf einer Analyse vom Typ **Electro-statics** (Elektrostatik) und **Magneto-statics** (Magnetostatik), vom leeren Modell bis zum Bericht: Ein Kupferstab wird an eine kleine Spannung angeschlossen, der durch ihn fließende Strom wird berechnet und das Magnetfeld dieses Stroms ausgewertet.

Die beiden Problemtypen arbeiten immer als Paar. **Electro-statics** berechnet das elektrische Potential, das elektrische Feld, die Stromdichte und die Joulesche Wärme. **Magneto-statics** übernimmt die Stromdichte und wertet mit dem Biot-Savart-Gesetz das von ihr erzeugte Magnetfeld aus. Die Reihenfolge ist wichtig, daher wird die Elektrostatik-Aufgabe immer zuerst gelöst.

Die Schritte sind:

1. Geometrie erstellen
2. Problem einrichten
3. Problem lösen
4. Ergebnisse auswerten
5. Bericht erstellen

Der Stab ist `0,1` `[m]` lang und hat einen quadratischen Querschnitt von `0,01` `[m]` mal `0,01` `[m]`. Mit diesen Abmessungen lassen sich die Handrechnungen am Ende der Einrichtung leicht nachvollziehen.

_Hinweis: Zahlenfelder verwenden das Dezimaltrennzeichen Ihres Systems, z. B. `0,01` statt `0.01` auf einem System mit Dezimalkomma. Die Screenshots in diesem Tutorial wurden auf einem solchen System erstellt._

## 1. Geometrie erstellen

### 1.1 Neues Modell erstellen

**Menü:** _Datei -> Neues Modell_

Geben Sie **Bar** als Modellnamen ein (die Beschreibung ist optional) und klicken Sie auf **OK**.

![Neues Modell](image-EM-New_model.png)

Da dem neu erstellten Modell kein Problem zugewiesen ist, erscheint der Dialog **Problem auswählen**. Klicken Sie auf **Vorerst überspringen**; das Problem wird in [Schritt 2](#2-problem-einrichten) ausgewählt, sobald die Geometrie fertig ist.

### 1.2 Stab zeichnen

**Menü:** _Geometrie -> Zeichnen -> Quader zeichnen_

Auf der rechten Seite des Hauptfensters wird das Panel **Objekt zeichnen** angezeigt. Stellen Sie die Werte so ein, dass der Stab entlang der X-Achse liegt:

| Eigenschaft | Wert |
|---|---|
| Position | 0;0;0 |
| Größe X | 0,1 |
| Größe Y | 0,01 |
| Größe Z | 0,01 |
| Unterteilungen X | 10 |
| Unterteilungen Y | 1 |
| Unterteilungen Z | 1 |

Um einen Wert zu ändern, doppelklicken Sie darauf, geben den neuen ein und drücken die _Eingabetaste_. Lassen Sie **Nahe Knoten zusammenführen** aktiviert, klicken Sie auf **OK** und bestätigen Sie dann die Frage **Objekte zeichnen?** mit **Ja**.

![Quader zeichnen](image-EM-Draw_hexahedron.png)

Der Stab wird dem Modell als eine **Flächen**-Entität aus Viereckelementen hinzugefügt. Die Abmessungen des Stabs werden im 3D-Bereich angezeigt.

### 1.3 Flächen markieren

Randbedingungen können nur Entitäten zugewiesen werden, und im Moment gehören alle Seiten des Stabs zu derselben **Flächen**-Entität. Teilen Sie sie durch **Markieren** in logische Flächen auf:

**Menü:** _Geometrie -> Fläche -> Fläche markieren_

Da nichts ausgewählt ist, ist **Alle Entitäten automatisch markieren** vorausgewählt. Behalten Sie den **Trennwinkel** `45` bei und klicken Sie auf **Ok**. Die Seiten werden nach ihrem Winkel gruppiert, sodass für jede der sechs Seiten des Stabs eine Entität entsteht.

![Fläche markieren](image-EM-Mark_surface_dialog.png)

Klappen Sie im **Modellbaum** die Gruppe **Flächen** auf. Die vier langen Seiten (**Surface 1** bis **Surface 4**) bestehen aus je zehn Elementen, die beiden Stirnflächen (**Surface 5** und **Surface 6**) aus einem einzigen Element. Die beiden Stirnflächen werden das elektrische Potential tragen; benennen Sie sie daher durch Doppelklick auf ihre Namen im **Modellbaum** um:

- **Surface 6**, die Fläche bei `x = 0`, in **Ground**
- **Surface 5**, die Fläche bei `x = 0.1`, in **Supply**

_Hinweis: Wenn Sie nicht sicher sind, um welche Fläche es sich handelt, wählen Sie eine Entität im **Modellbaum** aus, damit sie im 3D-Bereich hervorgehoben wird. Welche der beiden welche ist, spielt für das Ergebnis keine Rolle; nur das Vorzeichen der Stromrichtung hängt davon ab._

### 1.4 Volumennetz erzeugen

Beide Problemtypen werden auf einem Volumennetz gelöst.

**Menü:** _Geometrie -> Volumen -> Tetraedernetz erzeugen_

Die vorausgefüllten Werte im Dialog **3D-Netz erzeugen** (der Netzgenerator **Range**, **lineare** Elemente und ein **Maximales Elementvolumen** von `1e-08` `[m^3]`) sind ausreichend. Klicken Sie auf **OK**.

![3D-Netz erzeugen](image-EM-Generate_mesh_dialog.png)

Nach Abschluss der Vernetzung erscheint im **Modellbaum** eine neue Gruppe **Volumen** mit **Volume 1**. Mit den vorausgefüllten Werten besteht das Volumen aus 1693 Tetraedern und 517 Knoten. Die Meldung über die nahezu flachen Elemente in der **Anwendungsausgabe** ist eine Qualitätswarnung des Netzgenerators und kann bei diesem einfachen Stab ignoriert werden.

### 1.5 Modell speichern

**Menü:** _Datei -> Modell speichern_

Der Dialog **Modell speichern** schlägt den Dateinamen **Bar.json** und den Ordner **data** vor. Klicken Sie zum Übernehmen auf **Speichern**.

## 2. Problem einrichten

### 2.1 Problemtypen auswählen

**Menü:** _Problem -> Problem auswählen_ (oder die Schaltfläche **Problem auswählen** in der Werkzeugleiste oder im rechten Panel)

Klicken Sie auf die Kachel **Magneto-statics**. Die Kachel **Electro-statics** wird automatisch aktiviert und als **Erforderlich** gekennzeichnet, da das Magnetfeld aus der Stromdichte berechnet wird, die nur die Elektrostatik-Aufgabe liefert. Die unter den Kacheln angezeigte **Lösungsreihenfolge** ist **Electro-statics -> Magneto-statics**. **Modal analysis** ist als **Inkompatibel** gekennzeichnet. Klicken Sie auf **OK**.

![Problem auswählen](image-EM-Select_problem.png)

Keiner der beiden Problemtypen hat einen Zeitlöser, daher gibt es in der Registerkarte **Problem** nichts einzustellen.

### 2.2 Material zuweisen

Allen Modellentitäten muss ein Material zugewiesen sein, den Flächen ebenso wie dem Volumen. Andernfalls verweigert der Löser den Start mit dem Fehler **Entität ... hat kein Material zugewiesen.**

1. Klicken Sie im **Modellbaum** auf **Surface 1** und dann mit gedrückter _Umschalttaste_ auf **Volume 1**, um alle Entitäten auszuwählen.
2. Öffnen Sie die Registerkarte **Material** auf der rechten Seite des Hauptfensters.
3. Aktivieren Sie **Copper** (Kupfer).

![Material](image-EM-Material.png)

Wählen Sie **Copper** in der Liste aus, um seine Eigenschaften zu sehen. Die Elektrostatik benötigt drei davon:

| Eigenschaft | Wert für Kupfer | Verwendet für |
|---|---|---|
| Relative permittivity (relative Permittivität) | `1` | bestimmt das elektrische Feld |
| Electrical conductivity (elektrische Leitfähigkeit) | `5,95948e+07` `[S/m]` | wandelt das Feld in Stromdichte um |
| Density (Dichte) | `8 960` `[kg/m^3]` | muss vorhanden sein, wird nie gelesen |

Die Magnetostatik benötigt überhaupt keine Materialeigenschaft: Sie arbeitet im freien Raum und übernimmt nur die Stromdichte.

### 2.3 Randbedingungen zuweisen

Die einzige Randbedingung, die das Problem lösbar macht, ist **Electric potential** (elektrisches Potential). Ein Potential ist nur bis auf eine additive Konstante bestimmt, daher muss mindestens eines vorgegeben werden, und damit ein Strom fließt, sind zwei verschiedene Werte nötig. Weisen Sie sie den **Flächen**-Entitäten zu:

1. **Ground**
    - _Electric potential_
        - Electric potential = 0 `[V]`
2. **Supply**
    - _Electric potential_
        - Electric potential = 0,01 `[V]`

Gehen Sie für jede Entität so vor: Wählen Sie sie im **Modellbaum** aus, öffnen Sie die Registerkarte **Randbedingungen**, aktivieren Sie **Electric potential** und wählen Sie die Bedingung aus, damit ihr Wert im unteren Teil der Registerkarte angezeigt wird. Doppelklicken Sie dann auf den Wert, geben Sie den neuen ein und klicken Sie zur Bestätigung auf einen leeren Bereich der Registerkarte. Ein neu zugewiesenes Potential beginnt bei `1` `[V]`.

![Randbedingungen](image-EM-Boundary_conditions.png)

Weisen Sie keine **Charge density** (Ladungsdichte) zu. Ein Leiter mit vorgegebenen Potentialen an den Enden trägt keine Raumladung, und das Potential ist dann eine Gerade zwischen den beiden Enden.

Die Magnetostatik hat keine eigenen Rand-, Anfangs- oder Umgebungsbedingungen. Die Bedingungen **Electric potential** und **Charge density** in der Liste gehören zur Elektrostatik-Aufgabe und wirken über die Stromdichte auf das Magnetfeld.

### 2.4 Ergebnis vorhersagen

Überlegen Sie vor dem Lösen, was der Löser ausgeben sollte. Die Zahlen folgen aus dem Ohmschen Gesetz für einen gleichförmigen Stab der Länge `L` = 0,1 `[m]` mit dem Querschnitt `A` = 1e-4 `[m^2]` bei einer Potentialdifferenz `U` = 0,01 `[V]` und der Leitfähigkeit `sigma` = 5,95948e7 `[S/m]` von Kupfer:

```
E = U / L                       = 0.01 / 0.1                = 0.1      V/m
J = sigma * E                   = 5.95948e7 * 0.1           = 5.96e6   A/m^2
I = J * A                       = 5.96e6 * 1e-4             = 596      A
R = L / ( sigma * A )           = 0.1 / (5.95948e7 * 1e-4)  = 1.68e-5  ohm
P = U * I                       = 0.01 * 596                = 5.96     W
```

Nahe der Oberfläche in der Mitte einer langen Seite liegt die magnetische Flussdichte in der Größenordnung des Werts für einen runden Leiter mit dem Radius `r` = 0,005 `[m]`,

```
B = u0 * I / (2 * pi * r) = 1.2566e-6 * 596 / (2 * pi * 0.005) = 0.024 T
```

Da der Querschnitt quadratisch und nicht rund ist, ist der berechnete Wert etwas niedriger.

Der Strom ist groß, weil ein massiver Kupferstab ein ausgezeichneter Leiter ist und `0,01` `[V]` an ihm praktisch ein Kurzschluss sind. Ein elektrostatisches Modell berechnet bereitwillig auch Situationen, die das reale Bauteil zerstören würden.

## 3. Problem lösen

**Menü:** _Lösung -> Löser starten_

Das Modell muss gespeichert sein, bevor der Löser starten kann. Ein bereits einmal gespeichertes Modell wird automatisch erneut gespeichert. Danach erscheint der Dialog **Löser starten**.

![Löser starten](image-EM-Start_solver.png)

Der Dialog listet drei Warnungen auf: **Electro-statics: Keine implizite Randbedingung zugewiesen.**, **Magneto-statics: Keine explizite Randbedingung zugewiesen.** und **Magneto-statics: Keine implizite Randbedingung zugewiesen.** Sie sind für diese Einrichtung zu erwarten: Es werden nur explizite Potentiale verwendet, und die Magnetostatik benötigt überhaupt keine Randbedingung. Klicken Sie auf **OK**, um den Löser zu starten.

Der Löser läuft im Hintergrund, und seine Ausgabe wird in der Registerkarte **Prozessausgabe** unter dem 3D-Bereich angezeigt. Die beiden Aufgaben werden nacheinander gelöst: zuerst die Elektrostatik-Aufgabe, die die Statistik des elektrischen Potentials, des elektrischen Felds, der Stromdichte, der elektrischen Energie, des spezifischen elektrischen Widerstands und der Jouleschen Wärme ausgibt, dann die Magnetostatik-Aufgabe, die das Biot-Savart-Integral für die 1693 stromführenden Zellen an den 517 Knoten auswertet und die Statistik des Magnetfelds ausgibt. Die Berechnung ist beendet, wenn die Ausgabe mit **SOLVER - END** endet; auf diesem Netz dauert sie weniger als eine Sekunde.

![Prozessausgabe](image-EM-Process_output.png)

Die von der Elektrostatik-Aufgabe ausgegebenen Werte entsprechen der Vorhersage aus Schritt 2.4: Der Median des elektrischen Felds beträgt `0,1` `[V/m]`, die Stromdichte `5,95948e+06` `[A/m^2]`, der spezifische elektrische Widerstand `1,678e-08` `[V*m/A]` und die Joulesche Wärme `595948` `[W/m^3]`. Das Minimum dieser Elementvariablen ist `0`, weil die Flächenelemente einer Fläche mit der Dicke null keinen Strom führen. Das Maximum des Magnetfelds beträgt `0,0205` `[T]`.

Die Ausgabe der letzten Berechnung kann später über **Menü:** _Bericht -> Protokolldatei des Lösers_ eingesehen werden.

Wenn **Magnetic field** (Magnetfeld) null ergibt und das Protokoll warnt, dass kein Element einen Strom führt, prüfen Sie, ob sich die beiden Potentiale unterscheiden und ob das Material eine elektrische Leitfähigkeit hat.

## 4. Ergebnisse auswerten

Ergebnisse werden in der Registerkarte **Ergebnisse** auf die im **Modellbaum** ausgewählten Entitäten angewendet. Kehren Sie zur Registerkarte **Modell** unter dem 3D-Bereich zurück, deaktivieren Sie **Flächen**, aktivieren Sie **Volumen** und wählen Sie **Volume 1** aus. Öffnen Sie die Registerkarte **Ergebnisse**. Das Dropdown-Menü oben listet die berechneten Variablen auf:

- **Electric potential - Skalar** (elektrisches Potential)
- **Electric field - Vektor [3]** (elektrisches Feld)
- **Current density - Vektor [3]** (Stromdichte)
- **Electric energy - Skalar** (elektrische Energie)
- **Electrical resistivity - Skalar** (spezifischer elektrischer Widerstand)
- **Joule heat - Skalar** (Joulesche Wärme)
- **Magnetic field - Vektor [3]** (Magnetfeld)

Jede Variable behält ihre eigenen Anzeigeeinstellungen. Aktivieren Sie daher **Farbkarte** und **Legende anzeigen** für jede Variable, die Sie sehen möchten, und deaktivieren Sie **Legende anzeigen** beim Wechsel zu einer anderen Variablen, um mehrere Legenden im 3D-Bereich zu vermeiden.

### 4.1 Elektrisches Potential

Wählen Sie **Electric potential - Skalar** und aktivieren Sie **Farbkarte** und **Legende anzeigen**.

Das Potential fällt linear von `10` `[mV]` am Ende **Supply** auf `0` am Ende **Ground**, mit ebenen Äquipotentialflächen senkrecht zur Stabachse. Jede Krümmung in diesem gleichförmigen Stab würde bedeuten, dass das Netz nicht wie erwartet verbunden ist.

![Elektrisches Potential](image-EM-Electric_potential.png)

### 4.2 Elektrisches Feld, Stromdichte, spezifischer Widerstand und Joulesche Wärme

Wählen Sie die übrigen Variablen auf dieselbe Weise aus. **Electric field** und **Current density** sind auf Elementen berechnete Vektorvariablen, daher wird jedes Element in einer Farbe gezeichnet. Beide sind Dichten und unabhängig von der Elementgröße, sodass der Farbbereich bis `0,1` `[V/m]` bzw. `5,95948e+06` `[A/m^2]` reicht, wie in Schritt 2.4 vorhergesagt. Der Stab ist gleichmäßig gefärbt, da der Strom gleichmäßig durch seinen Querschnitt fließt.

**Electrical resistivity** ist die schnellste Kontrolle, ob das Material die Elemente erreicht hat. Sie beträgt auf jedem Element `1/5,95948e7` = `1,678e-8` `[V*m/A]`, unabhängig vom Feld. **Joule heat** ist die Verlustleistungsdichte `sigma * E^2` = `5,95948e5` `[W/m^3]`; multipliziert mit dem Volumen des Stabs (`1e-5` `[m^3]`) ergibt sie die `5,96` `[W]` aus Schritt 2.4. Um sie in eine Wärmeanalyse einzuspeisen, fügen Sie im Dialog **Problem auswählen** nach **Electro-statics** das Problem **Heat transfer** hinzu; siehe das Tutorial **Multiphysik**.

### 4.3 Magnetfeld

Wählen Sie **Magnetic field - Vektor [3]**. Es wird auf Knoten gespeichert, daher hat jeder Knoten einen Wert und die Darstellung ist glatt. Aktivieren Sie **Farbkarte** und **Legende anzeigen**. Der Farbbereich reicht von etwa `3,6e-8` `[T]` bis `0,0205` `[T]`.

![Magnetfeld](image-EM-Magnetic_field.png)

Was zu erwarten ist:

- Das Feld **umläuft den Stab** senkrecht zum Strom im Sinne der Rechte-Hand-Regel.
- Es ist **auf der Achse null** (blau in der Mitte der Stirnflächen) und wächst zur Oberfläche hin, wo es entlang der Mitte der langen Seiten am größten ist.
- Es ist **nahe den Enden** des Stabs **schwächer** als in der Mitte. Das Modell enthält nur den Stab selbst, sodass der Strom an einem Ende auftaucht und am anderen verschwindet; die Zuleitungen, die den Stromkreis schließen würden, fehlen. Das Ergebnis ist nur das Feld des modellierten Leiters.
- Der größte Wert, `20,5` `[mT]`, liegt etwa 15 % unter den in Schritt 2.4 für einen runden Leiter abgeschätzten `24` `[mT]`, weil beim quadratischen Querschnitt ein großer Teil des Stroms weiter von der Oberfläche entfernt ist als beim runden.

### 4.4 Vektorfeld

Ein Vektorfeld zeichnet eine Vektorvariable als Pfeile und zeigt so den Umlauf des Magnetfelds.

**Menü:** _Geometrie -> Vektorfeld -> Vektorfeld erstellen_

Wählen Sie im **Vektorfeld-Editor** in der Liste **Modell** **Volume 1** und in der Liste **Variablen** **Magnetic field** (sie enthält die Vektorvariablen der Entität: **Electric field**, **Current density** und **Magnetic field**), lassen Sie **3D-Vektorfeld** aktiviert und klicken Sie auf **OK**.

![Vektorfeld erstellen](image-EM-Create_vector_field.png)

Das Vektorfeld wird dem **Modellbaum** unter **Vektorfelder** hinzugefügt. Deaktivieren Sie **Volumen**, aktivieren Sie **Vektorfelder** und wählen Sie **Magnetic field** aus. Aktivieren Sie **Farbkarte** und **Pfeilspitzen** (in **Anzeigeeigenschaften** unter dem Baum), und verringern Sie, falls die Pfeile zu groß sind, den **Maßstab für Verformung und Pfeile**.

![Vektorfeld des Magnetfelds](image-EM-Magnetic_vector_field.png)

Mit denselben Schritten für **Current density** sehen Sie die Richtung des Stroms, vom Ende **Supply** zum Ende **Ground**.

## 5. Bericht erstellen

Bringen Sie den 3D-Bereich zuerst in den Zustand, den Sie veröffentlichen möchten, denn der Bericht enthält ein Bild davon: Aktivieren Sie nur **Volumen** (deaktivieren Sie **Vektorfelder**), wählen Sie **Volume 1** aus und zeigen Sie die Variable an, die Sie präsentieren möchten, hier **Magnetic field** mit **Farbkarte** und **Legende anzeigen**.

**Menü:** _Bericht -> Bericht erstellen_

Das Programm kann Berichte in mehreren Formaten erstellen (HTML, Markdown, ODT und PDF); alle sind standardmäßig aktiviert. Diesmal genügt ein **PDF**-Dokument, deaktivieren Sie daher alle Formate außer **Portable Document Format(PDF)** und klicken Sie auf **Ok**.

![Bericht erstellen](image-EM-Create_report.png)

Nach dem Erstellen des Berichts wird die Meldung **Documents have been generated.** (Dokumente wurden erstellt) angezeigt. Schließen Sie sie mit **OK**.

![Bericht erstellt](image-EM-Create_report-done.png)

Erstellte Dokumente werden nicht automatisch angezeigt. Öffnen Sie dazu die Registerkarte **Dokumente** auf der linken Seite des Hauptfensters, wo sie unter dem Modellnamen (**Bar**) aufgeführt sind: der Bericht (**Bar.pdf**) unter **Dokumente** und das im Bericht verwendete Bild des 3D-Bereichs (**Bar-00000001.png**) unter **Bilder**. Doppelklicken Sie auf das Dokument, das Sie ansehen möchten.

![Dokumentenbaum](image-EM-Document_tree.png)

Das Menü **Bericht** bietet speziellere Ansichten, die neben dem Bericht verwendet werden können: **Modellstatistik**, **Protokolldatei des Lösers**, **Konvergenz des Lösers** und **Überwachungspunkte**.

## 6. Fehlerbehebung

| Symptom | Ursache |
|---|---|
| **Entität ... hat kein Material zugewiesen.** beim Starten des Lösers | jeder Entität muss ein Material zugewiesen sein, den Flächen ebenso wie dem Volumen |
| Die Elektrostatik-Lösung konvergiert nicht | nirgends ist eine Bedingung **Electric potential** zugewiesen |
| Der ganze Stab liegt auf einem Potential | es wurde nur ein Potential zugewiesen, oder beide haben denselben Wert |
| **Entität hat ein Material zugewiesen, dem erforderliche Eigenschaften fehlen.** | dem Material fehlt relative Permittivität, elektrische Leitfähigkeit oder Dichte |
| Das Potential ist überall null außer auf den vorgegebenen Flächen | die Entität hat die relative Permittivität null und daher keine Steifigkeit |
| Der spezifische elektrische Widerstand ist überall null | die elektrische Leitfähigkeit ist null, daher fließt kein Strom |
| Das Magnetfeld ist überall null | keine Stromdichte: Die Potentiale sind gleich, oder das Material hat keine elektrische Leitfähigkeit |
| **Electro-statics** lässt sich nicht einzeln deaktivieren | zu erwarten, **Magneto-statics** benötigt es |
| Das Magnetfeld ist an den Enden des Stabs schwächer | zu erwarten, der Strompfad ist offen, siehe 4.3 |

## 7. Wie es weitergeht

- Die Theoriehandbücher **Elektrostatik** und **Magnetostatik** beschreiben die Gleichungen, alle Eingaben und die Einschränkungen beider Löser und zeigen, wie das Magnetfeld abseits des Leiters überprüft wird.
- Das Tutorial **Multiphysik** verkettet **Electro-statics** mit **Heat transfer** und **Stress analysis**, um die Wärmewirkung des Stroms zu zeigen.
- Werte an einem Punkt können mit **Überwachungspunkten** abgelesen werden, die über **Menü:** _Problem -> Überwachungspunkte definieren_ definiert und über **Menü:** _Bericht -> Überwachungspunkte_ angezeigt werden.
- Das Magnetfeld kann auch im Raum um den Leiter gezeigt werden, indem ein Luftbereich als separate Volumenentität mit einem Material ohne elektrische Leitfähigkeit vernetzt wird; siehe den Abschnitt **Ergebnisse und Datensätze** des Handbuchs **Magnetostatik**.
