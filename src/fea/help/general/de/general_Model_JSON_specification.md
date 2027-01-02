# Spezifikation der Modell-JSON-Datei

## 1. Überblick

Dieses Dokument beschreibt das JSON-Format eines Modells. Ein JSON-Objekt enthält ein Modell: sein Netz, seine Entitäten mit Materialien und Bedingungen, die Einstellungen des zu lösenden Problems und die berechneten Ergebnisse.

Die Dateien haben die Endung `.json` und die Kodierung UTF-8.

_Hinweis: Die Anwendung speichert neue Modelle in diesem Format. Modelle können auch in den Dateien `.rbm` (binär) und `.ram` (Text) gespeichert werden, die kleiner sind und schneller gelesen werden: Wählen Sie im Speicherdialog "Range-Modelldateien" und geben Sie dem Dateinamen die Endung `.rbm` oder `.ram`. Ein aus einer solchen Datei geöffnetes Modell wird in seinem ursprünglichen Format gespeichert._

## 2. Struktur der obersten Ebene

Die JSON-Datei enthält ein einziges Model-Objekt mit den folgenden Schlüsseln:

| Schlüssel | Typ | Beschreibung |
|-----|------|-------------|
| name | Zeichenkette | Name des Modells |
| description | Zeichenkette | Beschreibung des Modells |
| nodes | Array | Array von Node-Objekten, siehe [Netz](#4-netz) |
| elements | Array | Array von Element-Objekten |
| points | Array | Array von Point-Objekten, siehe [Entitäten](#5-entitäten) |
| lines | Array | Array von Line-Objekten |
| surfaces | Array | Array von Surface-Objekten |
| volumes | Array | Array von Volume-Objekten |
| vectorFields | Array | Array von Vector-Field-Objekten, siehe [Entitäten zur Ergebnisdarstellung](#7-entitäten-zur-ergebnisdarstellung) |
| scalarFields | Array | Array von Scalar-Field-Objekten |
| streamLines | Array | Array von Stream-Line-Objekten |
| cuts | Array | Array von Cut-Objekten |
| isos | Array | Array von Iso-Objekten |
| data | Objekt | Anzeigedaten des Modells mit einem einzigen booleschen Feld `selected` |
| problem | Problem-Objekt | Einstellungen des Problems, siehe [Problem](#8-problem) |
| results | Results-Objekt | Berechnete Ergebnisse, siehe [Ergebnisse](#9-ergebnisse) |
| surfaceNeighbors | Array | Nachbarn der Flächenelemente, siehe [Elementnachbarn](#43-elementnachbarn) |
| volumeNeighbors | Array | Nachbarn der Volumenelemente |

Die Datei enthält keine Formatversion.

## 3. Konventionen

**Optionale Schlüssel:** Ein Schlüssel, der fehlt oder einen Wert eines anderen Typs hat, behält seinen Standardwert. Nur `nodes` und `elements` müssen immer vorhanden sein. In den folgenden Tabellen als Pflicht gekennzeichnete Felder sind diejenigen, ohne die das Objekt nicht verwendbar ist.

**Indizes:** Knoten, Elemente und Entitäten haben keine eigene Kennung. Auf sie wird über ihre Position im Array verwiesen, beginnend mit 0.

**Vektor:** Ein Array aus genau 3 Zahlen `[x, y, z]`.

**Nicht endliche Zahlen:** JSON kann sie nicht darstellen, sie werden als Zeichenketten "nan", "inf" und "-inf" gespeichert.

**Ganzzahlen:** Anzahlen und Indizes müssen nicht negative ganze Zahlen sein. Ist auch nur ein Eintrag eines Index-Arrays ungültig, wird das gesamte Array ignoriert.

**Einheiten:** Alle Werte sind in SI-Einheiten angegeben, Koordinaten in `m`.

**Numerische Codes:** Einige Optionen werden als Zahlen und nicht als Namen gespeichert. Ein unbekannter Code wird ignoriert und der Standardwert verwendet.

## 4. Netz

### 4.1 Node-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| x | Zahl | Ja | X-Koordinate in `m` |
| y | Zahl | Ja | Y-Koordinate in `m` |
| z | Zahl | Ja | Z-Koordinate in `m` |

### 4.2 Element-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| type | Zeichenkette | Ja | Elementtyp, siehe die folgende Tabelle |
| nodeIDs | Array\<Ganzzahl\> | Ja | Indizes der Elementknoten, ihre Anzahl muss dem Elementtyp entsprechen |

| Typ | Entität | Knoten | Beschreibung |
|------|--------|-------|-------------|
| `elem-point` | Punkt | 1 | Punkt |
| `elem-truss1` | Linie | 2 | Lineare Linie |
| `elem-truss2` | Linie | 3 | Quadratische Linie: zwei Enden und die Mitte |
| `elem-triangle1` | Fläche | 3 | Lineares Dreieck |
| `elem-triangle2` | Fläche | 6 | Quadratisches Dreieck: drei Ecken und die Mitten der Kanten 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Fläche | 4 | Lineares Viereck |
| `elem-tetrahedron1` | Volumen | 4 | Lineares Tetraeder |
| `elem-tetrahedron2` | Volumen | 10 | Quadratisches Tetraeder: vier Ecken und die Mitten der Kanten 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Die Kennungen `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` und `elem-hexahedron1` sind für Elemente reserviert, die nicht implementiert sind.

_Hinweis: Die Kennung des linearen Vierecks wird `elem-1uadrilateral1` geschrieben. Die Schreibweise ist Teil des Dateiformats, `elem-quadrilateral1` wird nicht erkannt._

### 4.3 Elementnachbarn

`surfaceNeighbors` und `volumeNeighbors` enthalten für jedes Element des Modells ein Array von Elementindizes in der Reihenfolge von `elements`. Elemente anderer Art haben ein leeres Array. Zwei Elemente sind Nachbarn, wenn sie eine gemeinsame Kante (Flächenelemente) oder Seitenfläche (Volumenelemente) haben.

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Beide Schlüssel können weggelassen werden, die Nachbarn werden dann beim Öffnen der Datei berechnet. Dasselbe gilt, wenn die Listen nicht zu den Elementen passen.

## 5. Entitäten

### 5.1 Gemeinsame Felder

Alle Entitäten, auch die zur Ergebnisdarstellung, haben diese Felder:

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| name | Zeichenkette | Nein | Name der Entität |
| data | Display-Data-Objekt | Nein | Anzeigeeigenschaften |

### 5.2 Point-, Line-, Surface- und Volume-Objekt

Diese Entitäten bestehen aus Elementen. Zusätzlich zu den gemeinsamen Feldern haben sie:

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| elementIDs | Array\<Ganzzahl\> | Ja | Indizes der Elemente, die die Entität bilden |
| material | Material-Objekt | Nein | Material, siehe [Spezifikation der Material-JSON-Datei](general_Material_JSON_specification.md) |
| boundaryConditions | Array | Nein | Array von Boundary-Condition-Objekten |
| initialConditions | Array | Nein | Array von Initial-Condition-Objekten |
| environmentConditions | Array | Nein | Array von Environment-Condition-Objekten |

Eine Entität hat höchstens eine Bedingung jedes Typs. Wiederholt sich ein Typ, wird die letzte verwendet.

Fehlt `environmentConditions`, erhält die Entität die Standardwerte für Erdbeschleunigung und Temperatur. Ein leeres Array bedeutet, dass es keine Umgebungsbedingungen gibt.

Jede Entitätsart außer dem Volumen hat eine geometrische Eigenschaft:

| Entität | Feld | Typ | Beschreibung |
|--------|-------|------|-------------|
| Punkt | volume | Zahl | Volumen des Punkts in `m^3` |
| Linie | crossArea | Zahl | Querschnittsfläche der Linie in `m^2` |
| Fläche | thickness | Zahl | Dicke der Fläche in `m` |

### 5.3 Index der Entitätsgruppe

Felder mit dem Namen `elementGroupIDs` verweisen über einen gemeinsamen Index auf Entitäten. Er zählt zuerst alle Punkte, danach Linien, Flächen und Volumen. In einem Modell mit 1 Punkt, 0 Linien und 3 Flächen hat die erste Fläche den Index 1 und das erste Volumen den Index 4.

### 5.4 Display-Data-Objekt

| Feld | Typ | Standard | Beschreibung |
|-------|------|---------|-------------|
| visible | Boolesch | false | Entität wird angezeigt |
| selected | Boolesch | false | Entität ist ausgewählt |
| color | Array\<Ganzzahl\> | zufällig | Rot, Grün, Blau und Alpha (0-255), genau 4 Zahlen |
| drawWire | Boolesch | false | Als Drahtgitter zeichnen |
| drawEdges | Boolesch | false | Elementkanten zeichnen |
| drawNodes | Boolesch | false | Elementknoten zeichnen |
| drawElementNumbers | Boolesch | false | Elementnummern zeichnen |
| drawNodeNumbers | Boolesch | false | Knotennummern zeichnen |
| drawArrowHeads | Boolesch | false | Pfeilspitzen zeichnen |
| drawEqualArrowLength | Boolesch | false | Pfeile mit gleicher Länge zeichnen |
| drawArrowFrom | Boolesch | true | Pfeile zeigen vom Knoten weg, andernfalls zu ihm hin |
| drawBoundaryConditions | Boolesch | false | Symbole der Randbedingungen zeichnen |
| colorByPatch | Boolesch | false | Farbe nach Elementflicken |
| colorByViewFactor | Boolesch | false | Farbe nach Sichtfaktor |
| variables | Array | leer | Auf der Entität angezeigte Ergebnisse, Objekte mit den Feldern `type` (Zeichenkette, siehe [Variablen](#11-variablen)) und `displayType` (Ganzzahl) |

Der Wert `displayType` ist die Summe aus 1 (Farbe nach Wert) und 2 (Verformung nach Verschiebung), 0 zeigt nichts an.

_Hinweis: Entitäten sind nur sichtbar, wenn `visible` auf true gesetzt ist._

## 6. Bedingungen

### 6.1 Gemeinsame Felder

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| type | Zeichenkette | Ja | Typ der Bedingung, siehe die folgenden Tabellen |
| name | Zeichenkette | Ja | Name der Bedingung |
| components | Array | Ja | Array von Component-Objekten in der Reihenfolge der folgenden Tabellen |
| problemTypeMask | Ganzzahl | Ja | Summe der Codes der Problemtypen, für die die Bedingung gilt, siehe [Problemtypen](#10-problemtypen) |
| applyOnPoint | Boolesch | Nur Randbedingung | Bedingung ist auf Punkte anwendbar |
| applyOnLine | Boolesch | Nur Randbedingung | Bedingung ist auf Linien anwendbar |
| applyOnSurface | Boolesch | Nur Randbedingung | Bedingung ist auf Flächen anwendbar |
| applyOnVolume | Boolesch | Nur Randbedingung | Bedingung ist auf Volumen anwendbar |

_Hinweis: Diese Felder werden nicht aus dem Typ der Bedingung ergänzt. Alle müssen mit den in den folgenden Tabellen angegebenen Werten geschrieben werden._

### 6.2 Component-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| type | Zeichenkette | Ja | Vorgeschriebene Variable, siehe [Variablen](#11-variablen) |
| keyType | Zeichenkette | Nein | Größe, von der die Werte abhängen, `var-time` |
| table | Array | Ja | Array von Objekten mit den Feldern `key` (Zeit in `s`) und `value` (in den Einheiten der Variablen), mindestens eines |
| enabled | Boolesch | Nein | Komponente wird verwendet, true, falls nicht angegeben. Gilt für Bedingungen mit optionalen Komponenten |
| name | Zeichenkette | Nein | Name der Komponente, wird aus der Variablen übernommen, falls nicht angegeben |
| units | Zeichenkette | Nein | Einheiten der Komponente, werden aus der Variablen übernommen, falls nicht angegeben. Werte werden nicht umgerechnet |

Die Tabelle wird wie in der Materialdatei ausgewertet: Ein einzelner Eintrag ist ein konstanter Wert, Werte zwischen zwei Zeitpunkten werden linear interpoliert und außerhalb der Tabelle gilt der Wert des nächstgelegenen Eintrags.

### 6.3 Boundary-Condition-Objekt

Zusätzlich zu den gemeinsamen Feldern hat eine Randbedingung:

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| explicit | Boolesch | Ja | Bedingung schreibt den Wert der gelösten Variablen vor |
| optional | Boolesch | Ja | Komponenten können einzeln deaktiviert werden. True nur für `bc-displacement` |
| hasLocalDirection | Boolesch | Ja | Bedingung wirkt in einer lokalen Richtung. True nur für `bc-normal_displacement` und `bc-roller_displacement` |
| explicitLocalDirection | Boolesch | Nein | `direction` anstelle der durch die Geometrie gegebenen Richtung verwenden, false, falls nicht angegeben. Punkte verwenden immer `direction` |
| direction | Vektor | Nein | Lokale Richtung, `[0, 0, 1]`, falls nicht angegeben |

Die Spalte **Auf** nennt die Entitäten, auf die die Bedingung anwendbar ist: Punkt (P), Linie (L), Fläche (S) und Volumen (V).

| Typ | Name | Auf | explicit | problemTypeMask | Komponenten |
|------|------|----|----------|-----------------|------------|
| `bc-absorbing_boundary` | Absorbing boundary | P, L, S | false | 2049 | `var-acoustic_absorption_coefficient` |
| `bc-acoustic_impedance` | Acoustic impedance | P, L, S | false | 1 | `var-acoustic_impedance` |
| `bc-charge_density` | Charge density | P, L, S, V | false | 4 | `var-charge_density` |
| `bc-forced_convection` | Forced convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-velocity` |
| `bc-natural_convection` | Natural convection | S | false | 64 | `var-density`, `var-dynamic_viscosity`, `var-fluid_temperature`, `var-heat_capacity`, `var-hydraulic_diameter`, `var-thermal_conductivity`, `var-thermal_expansion_coefficient` |
| `bc-simple_convection` | Simple convection | S | false | 64 | `var-convection_coefficient`, `var-fluid_temperature` |
| `bc-displacement` | Displacement | P, L, S, V | true | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `bc-normal_displacement` | Normal displacement | S | true | 768 | `var-displacement` |
| `bc-roller_displacement` | Roller displacement | P, L, S | true | 768 | `var-displacement` |
| `bc-electric_potential` | Electric potential | P, L, S, V | true | 4 | `var-electric_potential` |
| `bc-force` | Force | P, L, S | false | 768 | `var-force_x`, `var-force_y`, `var-force_z` |
| `bc-force_ua` | Force (unit area) | S | false | 768 | `var-force_unit_area_x`, `var-force_unit_area_y`, `var-force_unit_area_z` |
| `bc-heat` | Heat | P, L, S, V | false | 96 | `var-heat` |
| `bc-heat_rate_ua` | Heat rate (unit area) | S | false | 96 | `var-heat_rate_area` |
| `bc-heat_rate_uv` | Heat rate (unit volume) | V | false | 96 | `var-heat_rate_volume` |
| `bc-velocity_outflow` | Velocity (inflow) | S | true | 1040 | `var-velocity` |
| `bc-volumetric_flow_rate` | Volumetric flow rate (inflow) | S | true | 1040 | `var-volume_flow_rate` |
| `bc-particle_concentration` | Particle concentration | P, L, S | true | 2 | `var-particle_concentration` |
| `bc-particle_flux` | Particle flux (unit area) | S | false | 2 | `var-particle_flux` |
| `bc-particle_mass_transfer` | Particle mass transfer | S | false | 2 | `var-particle_mass_transfer_coefficient`, `var-particle_ambient_concentration` |
| `bc-particle_rate` | Particle rate | P, L, S, V | false | 2 | `var-particle_rate` |
| `bc-pressure` | Pressure | S | false | 768 | `var-pressure` |
| `bc-pressure_explicit` | Pressure (explicit) | S | true | 1040 | `var-pressure` |
| `bc-pressure_implicit` | Pressure (implicit) | S | false | 16 | `var-pressure` |
| `bc-radiation_boundary` | Radiation boundary | S | false | 128 | `var-radiation_emitter`, `var-radiation_receiver`, `var-patch_area`, `var-patch_size`, `var-separation_angle` |
| `bc-temperature` | Temperature | P, L, S, V | true | 96 | `var-temperature` |
| `bc-velocity` | Velocity | P, L, S | false | 1 | `var-velocity` |
| `bc-velocity_potential` | Velocity potential | P, L, S | true | 1 | `var-potential` |
| `bc-volume_fraction` | Volume fraction (inflow) | S | true | 16 | `var-vof` |
| `bc-wall` | Wall | P, L, S | true | 16 | - |
| `bc-wall_frictionless` | Wall (frictionless) | P, L, S | true | 16 | - |
| `bc-wave_displacement` | Wave displacement | P, L, S, V | true | 2048 | `var-wave_displacement` |
| `bc-weight` | Weight | P, L, S | false | 768 | `var-weight` |

### 6.4 Initial-Condition-Objekt

Eine Anfangsbedingung hat nur die gemeinsamen Felder.

| Typ | Name | problemTypeMask | Komponenten |
|------|------|-----------------|------------|
| `ic-displacement` | Displacement | 768 | `var-displacement_x`, `var-displacement_y`, `var-displacement_z` |
| `ic-electric_potential` | Electric potential | 4 | `var-electric_potential` |
| `ic-particle_contamination` | Particle concentration | 2 | `var-particle_concentration` |
| `ic-pressure` | Pressure | 1808 | `var-pressure` |
| `ic-structural_velocity` | Structural velocity | 256 | `var-structural_velocity_x`, `var-structural_velocity_y`, `var-structural_velocity_z` |
| `ic-temperature` | Temperature | 224 | `var-temperature` |
| `ic-velocity` | Velocity | 1040 | `var-velocity_x`, `var-velocity_y`, `var-velocity_z` |
| `ic-velocity_potential` | Velocity potential | 1 | `var-potential` |
| `ic-velocity_potential_velocity` | Velocity potential / s | 1 | `var-potential_velocity` |
| `ic-wave_displacement` | Wave displacement | 2048 | `var-wave_displacement` |

### 6.5 Environment-Condition-Objekt

Eine Umgebungsbedingung hat nur die gemeinsamen Felder.

| Typ | Name | problemTypeMask | Komponenten |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Entitäten zur Ergebnisdarstellung

Alle haben die [gemeinsamen Felder](#51-gemeinsame-felder) einer Entität. Das Feld `variableType` ist eine Kennung aus [Variablen](#11-variablen), das Feld `elementGroupIDs` nennt die Entitäten, auf denen das Ergebnis gezeichnet wird, siehe [Index der Entitätsgruppe](#53-index-der-entitätsgruppe).

| Objekt | Feld | Typ | Pflicht | Beschreibung |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Zeichenkette | Ja | Angezeigte Variable |
| Vector Field | elementGroupIDs | Array\<Ganzzahl\> | Ja | Entitäten, auf denen das Feld gezeichnet wird |
| Vector Field | type3d | Boolesch | Nein | Dreidimensionale Pfeile zeichnen, true, falls nicht angegeben |
| Scalar Field | variableType | Zeichenkette | Ja | Angezeigte Variable |
| Scalar Field | elementGroupIDs | Array\<Ganzzahl\> | Ja | Entitäten, auf denen das Feld gezeichnet wird |
| Scalar Field | type3d | Boolesch | Nein | Dreidimensionale Symbole zeichnen, true, falls nicht angegeben |
| Scalar Field | minPointSize | Zahl | Nein | Kleinste Punktgröße, 0, falls nicht angegeben |
| Scalar Field | maxPointSize | Zahl | Nein | Größte Punktgröße, 10, falls nicht angegeben |
| Stream Line | variableType | Zeichenkette | Ja | Vektorvariable, der die Linie folgt |
| Stream Line | position | Vektor | Ja | Startposition in `m` |
| Stream Line | lineWidth | Ganzzahl | Nein | Linienstärke in Pixeln (1-16), 1, falls nicht angegeben |
| Cut | plane | Objekt | Ja | Schnittebene mit den Feldern `position` (Vektor) und `normal` (Vektor) |
| Cut | elementGroupIDs | Array\<Ganzzahl\> | Ja | Entitäten, die geschnitten werden |
| Iso | variableType | Zeichenkette | Ja | Variable, aus der die Fläche erzeugt wird |
| Iso | variableValue | Zahl | Ja | Wert der Variablen auf der Fläche |
| Iso | elementGroupIDs | Array\<Ganzzahl\> | Ja | Entitäten, in denen die Fläche erzeugt wird |

## 8. Problem

### 8.1 Problem-Objekt

| Feld | Typ | Beschreibung |
|-------|------|-------------|
| taskTree | Task-Objekt | Zu lösende Problemtypen und ihre Reihenfolge |
| timeSolver | Time-Solver-Objekt | Zeitabhängige Lösung |
| matrixSolvers | Array | Array von Matrix-Solver-Objekten |
| monitoringPoints | Objekt | Objekt mit einem einzigen Feld `points`, einem Array von Monitoring-Point-Objekten |
| setup | Setup-Objekt | Einstellungen der einzelnen Problemtypen |

### 8.2 Task-Objekt

| Feld | Typ | Standard | Beschreibung |
|-------|------|---------|-------------|
| problemType | Zeichenkette | "" | Problemtyp, siehe [Problemtypen](#10-problemtypen). Eine leere Zeichenkette ist eine Gruppe von Aufgaben |
| children | Array | leer | Array von nacheinander gelösten Task-Objekten, nur von einer Gruppe verwendet |
| nIterations | Ganzzahl | 1 | Anzahl der Wiederholungen der Gruppe |
| cvgValue | Zahl | 1e-5 | Konvergenzwert, der die Wiederholungen vorzeitig beendet, bei 0 werden alle ausgeführt |

Die oberste Aufgabe ist eine Gruppe, die Problemtypen sind ihr untergeordnet:

```json
"taskTree": {
    "problemType": "",
    "nIterations": 1,
    "children": [
        { "problemType": "prb-heat" },
        { "problemType": "prb-stress" }
    ]
}
```

### 8.3 Time-Solver-Objekt

| Feld | Typ | Standard | Beschreibung |
|-------|------|---------|-------------|
| enabled | Boolesch | false | Zeitabhängiges Problem lösen |
| timeMarchApproximation | Ganzzahl | 0 | 0 - zentrale Differenz, 1 - Rückwärtsdifferenz, 2 - Vorwärtsdifferenz |
| inputStartTime | Zahl | 0 | Startzeit in `s` |
| inputTimeStepSize | Zahl | 0.001 | Zeitschrittweite in `s` |
| inputNTimeSteps | Ganzzahl | 1 | Anzahl der Zeitschritte |
| outputFrequency | Ganzzahl | 1 | Ergebnisse werden bei jedem n-ten Zeitschritt gespeichert |
| times | Array\<Zahl\> | ein Schritt | Zeiten aller Zeitschritte in `s` |
| currentTimeStep | Ganzzahl | 0 | Index des aktuellen Zeitschritts in `times` |
| computedTime | Zahl | 0 | Zuletzt berechnete Zeit in `s` |

### 8.4 Matrix-Solver-Objekt

| Feld | Typ | Standard | Beschreibung |
|-------|------|---------|-------------|
| type | Ganzzahl |  | 1 - Verfahren der konjugierten Gradienten (CG), 2 - verallgemeinertes Verfahren der minimalen Residuen (GMRES) |
| nInnerIterations | Ganzzahl | 10 (CG), 200 (GMRES) | Anzahl der inneren Iterationen |
| nOuterIterations | Ganzzahl | 1000 (CG), 10 (GMRES) | Anzahl der äußeren Iterationen |
| solverCvgValue | Zahl | 1e-10 | Konvergenzwert |
| outputFrequency | Ganzzahl | 100 | Konvergenz wird bei jeder n-ten Iteration geschrieben |

Ein Objekt ohne gültigen `type` wird ignoriert. Ein nicht aufgeführter Löser behält seine Standardkonfiguration.

### 8.5 Monitoring-Point-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| variableType | Zeichenkette | Ja | Überwachte Variable, siehe [Variablen](#11-variablen) |
| position | Vektor | Ja | Position in `m` |

### 8.6 Setup-Objekt

| Objekt | Feld | Typ | Standard | Beschreibung |
|--------|-------|------|---------|-------------|
|  | restart | Boolesch | false | Mit den gespeicherten Ergebnissen fortfahren |
| radiationSetup | resolution | Ganzzahl | 200 | Auflösung der Sichtfaktoren: 100 - niedrig, 200 - mittel, 300 - hoch |
| radiationSetup | viewFactorMatrixFile | Zeichenkette | "" | Datei der Sichtfaktormatrix |
| modalSetup | method | Ganzzahl | 1 | 0 - dominante Eigenform, 1 - mehrere Eigenformen |
| modalSetup | nIterations | Ganzzahl | 100 | Anzahl der Iterationen |
| modalSetup | nModesToExtract | Ganzzahl | 10 | Anzahl der zu bestimmenden Eigenformen |
| modalSetup | convergenceValue | Zahl | 1e-9 | Konvergenzwert |
| modalSetup | mode | Ganzzahl | 0 | Index der aktuellen Eigenform |
| modalSetup | frequency | Zahl | 0 | Frequenz der aktuellen Eigenform in `Hz` |
| meshSetup | variables | Array\<Zeichenkette\> | leer | Variablen, nach denen das Netz verfeinert wird |
| meshSetup | minEdgeLength | Zahl | 0 | Kleinste Kantenlänge in `m` |
| meshSetup | maxEdgeLength | Zahl | 0 | Größte Kantenlänge in `m` |
| acousticSetup | analysisType | Ganzzahl | 0 | 0 - transient, 1 - harmonisch |
| acousticSetup | frequencyStart | Zahl | 20 | Erste Frequenz in `Hz` |
| acousticSetup | frequencyStep | Zahl | 20 | Frequenzschritt in `Hz` |
| acousticSetup | nFrequencies | Ganzzahl | 1 | Anzahl der Frequenzen |
| acousticSetup | referencePressure | Zahl | 2e-5 | Bezugsdruck des Schalldruckpegels in `Pa` |
| acousticSetup | frequencyIndex | Ganzzahl | 0 | Index der aktuellen Frequenz |
| particleSetup | maximumSaturation | Zahl | 0 | Höchstmögliche Konzentration in `kg/m^3`, 0 bedeutet unbegrenzt |
| particleSetup | diffusionCoefficient | Zahl | 0 | Diffusionskoeffizient in `m^2/s` |
| stressSetup | transientType | Ganzzahl | 0 | 0 - dynamisch, 1 - quasistatisch |
| stressSetup | hhtAlpha | Zahl | 0 | Hilber-Hughes-Taylor-Koeffizient von -1/3 bis 0 |
| stressSetup | lumpedMass | Boolesch | false | Konzentrierte Massenmatrix verwenden |
| fluidSetup | turbulenceModel | Ganzzahl | 0 | 0 - keines (laminar), 1 - Nullgleichungsmodell, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Zahl | 0.05 | Turbulenzintensität am Einlass von 0 bis 1, verwendet von k-epsilon |
| fluidSetup | interfaceTracking | Boolesch | false | Grenzfläche zweier Fluide verfolgen |

## 9. Ergebnisse

Ein nicht gelöstes Modell benötigt dieses Objekt nicht.

### 9.1 Results-Objekt

| Feld | Typ | Beschreibung |
|-------|------|-------------|
| nNodes | Ganzzahl | Anzahl der Knoten, zu denen die Ergebnisse gehören |
| nElements | Ganzzahl | Anzahl der Elemente, zu denen die Ergebnisse gehören |
| variables | Array | Array von Variable-Objekten |
| supportReactions | Array | Array von Support-Reaction-Objekten |
| appliedLoad | Vektor | Gesamte aufgebrachte Last in `N` |

Die Größen `nNodes` und `nElements` werden beim Öffnen der Datei aus dem Netz übernommen. Eine Variable, deren Anzahl von Werten nicht zum Netz passt, wird entfernt.

### 9.2 Variable-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|-------|------|----------|-------------|
| type | Zeichenkette | Ja | Variablentyp, siehe [Variablen](#11-variablen) |
| applyType | Ganzzahl | Ja | Wozu die Werte gehören: 1 - Knoten, 2 - Elemente |
| name | Zeichenkette | Ja | Name der Variablen |
| units | Zeichenkette | Ja | Einheiten der Variablen |
| vectors | Array | Ja | Ein Objekt für einen Skalar, drei (x, y, z) für einen Vektor |
| data | Objekt | Nein | Anzeigeeinstellungen der Variablen |

Jedes Objekt in `vectors` hat die Felder `name` (Zeichenkette), `units` (Zeichenkette) und `values` (Array\<Zahl\>) mit einem Wert je Knoten oder Element.

Das Objekt `data` hat die Felder:

| Feld | Typ | Beschreibung |
|-------|------|-------------|
| minDisplayValue | Zahl | Kleinster angezeigter Wert |
| maxDisplayValue | Zahl | Größter angezeigter Wert |
| displayValueRange | Boolesch | Wertebereich anzeigen |
| valueRangeName | Zeichenkette | Name des Wertebereichs |
| scale | Zahl | Skalierung der Vektoren oder der Verformung |

### 9.3 Support-Reaction-Objekt

| Feld | Typ | Beschreibung |
|-------|------|-------------|
| entityType | Ganzzahl | Art der stützenden Entität: 1 - Punkt, 2 - Linie, 4 - Fläche, 8 - Volumen |
| name | Zeichenkette | Name der stützenden Entität |
| force | Vektor | Reaktionskraft in `N` |

## 10. Problemtypen

| Typ | Name | Code |
|------|------|------|
| `prb-acoustics` | Acoustics | 1 |
| `prb-contaminant` | Contaminant dispersion | 2 |
| `prb-electrostatics` | Electro-statics | 4 |
| `prb-magnetostatics` | Magneto-statics | 8 |
| `prb-fluid` | Incompressible viscous flow | 16 |
| `prb-fluid-heat` | Heat transfer in fluids | 32 |
| `prb-heat` | Heat transfer | 64 |
| `prb-radiative_heat` | Radiative heat transfer | 128 |
| `prb-stress` | Stress analysis | 256 |
| `prb-stress-modal` | Modal analysis | 512 |
| `prb-potential` | Flow through porous media | 1024 |
| `prb-wave` | Wave - general | 2048 |
| `prb-mesh` | Mesh reconstruction | 4096 |

_Hinweis: Das allgemeine Wellenproblem (`prb-wave`) ist reserviert und wird von der Anwendung nicht angeboten._

Der Code wird in `problemTypeMask` verwendet. Zum Beispiel steht 96 (32 + 64) sowohl für Wärmeübertragung in Fluiden als auch für Wärmeübertragung.

## 11. Variablen

| Typ | Name | Einheiten |
|------|------|-------|
| `var-acceleration` | Acceleration | `m/s^2` |
| `var-acceleration_x` | Acceleration in X direction | `m/s^2` |
| `var-acceleration_y` | Acceleration in Y direction | `m/s^2` |
| `var-acceleration_z` | Acceleration in Z direction | `m/s^2` |
| `var-acoustic_absorption_coefficient` | Acoustic absorption coefficient | - |
| `var-acoustic_damping_factor` | Acoustic damping factor | `1/s` |
| `var-acoustic_impedance` | Acoustic impedance | `Pa*s/m` |
| `var-acoustic_intensity` | Acoustic intensity | `W/m^2` |
| `var-acoustic_particle_velocitty` | Acoustic particle velocity | `m/s` |
| `var-acoustic_phase` | Acoustic phase | `Deg` |
| `var-acoustic_pressure` | Acoustic pressure | `Pa` |
| `var-acoustic_sound_pressure_level` | Sound pressure level | `dB` |
| `var-charge_density` | Charge density | `C/m^3` |
| `var-convection_coefficient` | Convection coefficient | `W/(m^2*K)` |
| `var-current_density` | Current density | `A/m^2` |
| `var-current_density_x` | Current density in X direction | `A/m^2` |
| `var-current_density_y` | Current density in Y direction | `A/m^2` |
| `var-current_density_z` | Current density in Z direction | `A/m^2` |
| `var-density` | Density | `kg/m^3` |
| `var-displacement` | Displacement | `m` |
| `var-displacement_x` | Displacement in X direction | `m` |
| `var-displacement_y` | Displacement in Y direction | `m` |
| `var-displacement_z` | Displacement in Z direction | `m` |
| `var-dynamic_viscosity` | Dynamic viscosity | `kg/(m*s)` |
| `var-electric_energy` | Electric energy | `J/m^3` |
| `var-electric_field` | Electric field | `V/m` |
| `var-electric_field_x` | Electric field in X direction | `V/m` |
| `var-electric_field_y` | Electric field in Y direction | `V/m` |
| `var-electric_field_z` | Electric field in Z direction | `V/m` |
| `var-electric_potential` | Electric potential | `V` |
| `var-electrical_conductivity` | Electrical conductivity | `S/m` |
| `var-electrical_resistivity` | Electrical resistivity | `V*m/A` |
| `var-emissivity` | Emissivity | - |
| `var-fluid_temperature` | Fluid temperature | `K` |
| `var-frequency` | Frequency | `Hz` |
| `var-force` | Force | `N` |
| `var-force_x` | Force in X direction | `N` |
| `var-force_y` | Force in Y direction | `N` |
| `var-force_z` | Force in Z direction | `N` |
| `var-force_unit_area` | Force per unit area | `N/m^2` |
| `var-force_unit_area_x` | Force per unit area in X direction | `N/m^2` |
| `var-force_unit_area_y` | Force per unit area in Y direction | `N/m^2` |
| `var-force_unit_area_z` | Force per unit area in Z direction | `N/m^2` |
| `var-g_acceleration` | Gravitational acceleration | `m/s^2` |
| `var-g_acceleration_x` | Gravitational acceleration in X direction | `m/s^2` |
| `var-g_acceleration_y` | Gravitational acceleration in Y direction | `m/s^2` |
| `var-g_acceleration_z` | Gravitational acceleration in Z direction | `m/s^2` |
| `var-heat_capacity` | Heat capacity | `J/(kg*K)` |
| `var-heat` | Heat | `W` |
| `var-heat_flux` | Heat flux | `W/m^2` |
| `var-heat_flux_x` | Heat flux in X direction | `W/m^2` |
| `var-heat_flux_y` | Heat flux in Y direction | `W/m^2` |
| `var-heat_flux_z` | Heat flux in Z direction | `W/m^2` |
| `var-heat_radiation` | Heat - radiation part | `W/m^2` |
| `var-heat_rate_area` | Heat per unit area | `W/m^2` |
| `var-heat_rate_volume` | Heat per unit volume | `W/m^3` |
| `var-heat_transfer_coefficientt` | Heat transfer coefficient | `W/(m^2*K)` |
| `var-hydraulic_diameter` | Hydraulic diameter | `m` |
| `var-iteration` | Iteration | - |
| `var-joule_heat` | Joule heat | `W/m^3` |
| `var-magnetic_field` | Magnetic field | `T` |
| `var-magnetic_field_x` | Magnetic field in X direction | `T` |
| `var-magnetic_field_y` | Magnetic field in Y direction | `T` |
| `var-magnetic_field_z` | Magnetic field in Z direction | `T` |
| `var-mass_flow_rate` | Mass flow rate | `kg/s` |
| `var-mass_flow_rate_x` | Mass flow rate in X direction | `kg/s` |
| `var-mass_flow_rate_y` | Mass flow rate in Y direction | `kg/s` |
| `var-mass_flow_rate_z` | Mass flow rate in Z direction | `kg/s` |
| `var-modulus_of_elasticity` | Modulus of elasticity | `Pa` |
| `var-particle_ambient_concentration` | Ambient particle concentration | `kg/m^3` |
| `var-particle_concentration` | Particle concentration | `kg/m^3` |
| `var-particle_flux` | Particle flux | `kg/(m^2*s)` |
| `var-particle_mass_transfer_coefficient` | Mass transfer coefficient | `m/s` |
| `var-particle_rate` | Particle rate | `kg/(m^3*s)` |
| `var-patch_area` | Patch area | `m^2` |
| `var-patch_size` | Patch size | - |
| `var-permeability_to_fluids` | Permeability to fluids | `m^2` |
| `var-pressure` | Pressure | `Pa` |
| `var-poisson_ratio` | Poisson ratio | - |
| `var-potential` | Potential | - |
| `var-potential_imaginary` | Potential (imaginary part) | - |
| `var-potential_velocity` | Potential / s | `1/s` |
| `var-potential_acceleration` | Potential / s^2 | `1/s^2` |
| `var-radiation_emitter` | Radiation emitter | - |
| `var-radiation_receiver` | Radiation receiver | - |
| `var-rayleigh_mass_damping` | Rayleigh mass damping coefficient | `1/s` |
| `var-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient | `s` |
| `var-relative_permittivity` | Relative permittivity | - |
| `var-relative_saturation` | Relative saturation | - |
| `var-separation_angle` | Separation angle | `Deg` |
| `var-sound_speed` | Speed of sound | `m/s` |
| `var-stress` | Stress | `Pa` |
| `var-stress_x` | Normal stress in X direction | `Pa` |
| `var-stress_y` | Normal stress in Y direction | `Pa` |
| `var-stress_z` | Normal stress in Z direction | `Pa` |
| `var-stress_xy` | Shear stress in XY plane | `Pa` |
| `var-stress_xz` | Shear stress in XZ plane | `Pa` |
| `var-stress_yz` | Shear stress in YZ plane | `Pa` |
| `var-stress_von_mises` | Von Mises stress | `Pa` |
| `var-stress_normal` | Normal stress | `Pa` |
| `var-stress_shear` | Shear stress | `Pa` |
| `var-structural_acceleration` | Structural acceleration | `m/s^2` |
| `var-structural_velocity` | Structural velocity | `m/s` |
| `var-structural_velocity_x` | Structural velocity in X direction | `m/s` |
| `var-structural_velocity_y` | Structural velocity in Y direction | `m/s` |
| `var-structural_velocity_z` | Structural velocity in Z direction | `m/s` |
| `var-temperature` | Temperature | `K` |
| `var-thermal_conductivity` | Thermal conductivity | `W/(m*K)` |
| `var-thermal_expansion_coefficient` | Thermal expansion coefficient | `1/K` |
| `var-time` | Time | `s` |
| `var-turbulent_dissipation_rate` | Turbulent dissipation rate | `m^2/s^3` |
| `var-turbulent_kinetic_energy` | Turbulent kinetic energy | `m^2/s^2` |
| `var-turbulent_viscosity` | Turbulent viscosity | `kg/(m*s)` |
| `var-velocity` | Velocity | `m/s` |
| `var-velocity_x` | Velocity in X direction | `m/s` |
| `var-velocity_y` | Velocity in Y direction | `m/s` |
| `var-velocity_z` | Velocity in Z direction | `m/s` |
| `var-vof` | Volume fraction | `%` |
| `var-volume_flow_rate` | Volumetric flow rate | `m^3/s` |
| `var-wave_displacement` | Wave displacement | - |
| `var-weight` | Weight | `kg` |
| `var-y_plus` | Dimensionless wall distance y+ | `N/A` |
| `var-length` | Length | `m` |
| `var-area` | Area | `m^2` |
| `var-volume` | Volume | `m^3` |

_Hinweis: Die Kennungen `var-acoustic_particle_velocitty` und `var-heat_transfer_coefficientt` sind einschließlich ihrer Schreibweise Teil des Dateiformats._

## 12. Beispiel

Das folgende Beispiel zeigt ein Stahltetraeder mit vorgeschriebener Temperatur auf einer Seitenfläche, vorbereitet für eine Wärmeübertragungsberechnung:

```json
{
    "name": "Tetrahedron",
    "nodes": [
        { "x": 0.0, "y": 0.0, "z": 0.0 },
        { "x": 1.0, "y": 0.0, "z": 0.0 },
        { "x": 0.0, "y": 1.0, "z": 0.0 },
        { "x": 0.0, "y": 0.0, "z": 1.0 }
    ],
    "elements": [
        { "type": "elem-triangle1", "nodeIDs": [0, 2, 1] },
        { "type": "elem-tetrahedron1", "nodeIDs": [0, 1, 2, 3] }
    ],
    "surfaces": [
        {
            "name": "Heated face",
            "data": { "visible": true },
            "elementIDs": [0],
            "thickness": 0.0,
            "boundaryConditions": [
                {
                    "type": "bc-temperature",
                    "name": "Temperature",
                    "components": [
                        {
                            "type": "var-temperature",
                            "keyType": "var-time",
                            "table": [ { "key": 0.0, "value": 350.0 } ]
                        }
                    ],
                    "problemTypeMask": 96,
                    "applyOnPoint": true,
                    "applyOnLine": true,
                    "applyOnSurface": true,
                    "applyOnVolume": true,
                    "explicit": true,
                    "optional": false,
                    "hasLocalDirection": false
                }
            ]
        }
    ],
    "volumes": [
        {
            "name": "Body",
            "data": { "visible": true },
            "elementIDs": [1],
            "material": {
                "name": "Steel",
                "state": "3",
                "properties": [
                    { "type": "prop-density", "table": [ { "key": 293.15, "value": 7850 } ] },
                    { "type": "prop-emissivity", "table": [ { "key": 293.15, "value": 0.7 } ] },
                    { "type": "prop-heat_capacity", "table": [ { "key": 293.15, "value": 440 } ] },
                    { "type": "prop-thermal_conductivity", "table": [ { "key": 293.15, "value": 50 } ] }
                ]
            }
        }
    ],
    "problem": {
        "taskTree": {
            "problemType": "",
            "children": [
                { "problemType": "prb-heat" }
            ]
        }
    }
}
```

## 13. Hinweise zur Implementierung

**Konsistenz:** Eine Datei wird abgelehnt, wenn ein Element einen unbekannten Typ oder eine falsche Anzahl von Knoten hat oder wenn `nodeIDs` oder `elementIDs` einen nicht vorhandenen Index enthalten. Ungültige Indizes in `elementGroupIDs` werden entfernt. Entitäten dürfen nur Elemente ihrer eigenen Art enthalten.

**Komprimierung:** Eine Datei mit der Endung `.json.gz` ist dasselbe JSON, mit gzip komprimiert, meist auf etwa ein Viertel der Größe. Sie kann mit gängigen Programmen entpackt werden. Die Anwendung schreibt sie, wenn *Layout der JSON-Datei* in den *Anwendungseinstellungen* auf *Komprimiert* gesetzt ist oder wenn im Speicherdialog "Komprimierte JSON-Modelldateien" ausgewählt ist.

**Datensätze:** Jeder Zeitschritt, jede Mode oder Frequenz einer zeitabhängigen, modalen oder harmonischen Lösung wird in einer eigenen Datei gespeichert, z. B. `model-00000012.json`. Die Modelldatei `model.json` ist ein vollständiges Modell mit den Ergebnissen des zuletzt gespeicherten Datensatzes. Ein Modell ohne eine solche Lösung ist eine einzige Datei.

**Unbekannte Typen:** Abgesehen von Elementtypen wird eine unbekannte Typkennung nicht als Fehler gemeldet. Sie wird durch den Typ "none" ersetzt, z. B. `var-none`.

**Unbekannter Inhalt:** Unbekannte Schlüssel werden ignoriert und gehen beim Speichern des Modells verloren.

**Reihenfolge der Schlüssel:** Die Reihenfolge der Schlüssel ist ohne Bedeutung. Die Bibliothek schreibt alle Schlüssel in alphabetischer Reihenfolge.
