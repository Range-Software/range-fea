# Spezifikation der Material-JSON-Datei

## 1. Überblick

Dieses Dokument beschreibt das JSON-Dateiformat, in dem Materialien gespeichert werden. Eine Datei enthält ein Material: seine Kennung, seinen Aggregatzustand und eine Liste von Materialeigenschaften. Jede Eigenschaft ist eine Tabelle von Werten in Abhängigkeit von der Temperatur.

Die Dateien verwenden die Erweiterung `.json` und die Kodierung UTF-8.

## 2. Struktur der obersten Ebene

Die JSON-Datei enthält ein einziges Material-Objekt mit folgenden Schlüsseln:

| Schlüssel | Typ | Pflicht | Beschreibung |
|-----------|-----|---------|--------------|
| id | Zeichenkette (UUID) | Nein | Eindeutige Kennung des Materials. Fehlt sie, wird eine neue erzeugt |
| name | Zeichenkette | Ja | In der Anwendung angezeigter Materialname (z. B. "Steel S355") |
| state | Zeichenkette | Nein | Aggregatzustand, siehe [Aggregatzustand](#3-aggregatzustand). Fehlt er, ist er nicht festgelegt |
| properties | Array | Ja | Array von Property-Objekten |

Die Datei enthält keine Formatversion.

## 3. Aggregatzustand

Der Aggregatzustand ist eine **als Zeichenkette gespeicherte** Zahl. Eine einfache JSON-Zahl (`3` statt `"3"`) wird ignoriert, und der Aggregatzustand bleibt nicht festgelegt.

| Wert | Beschreibung |
|------|--------------|
| "0" | Nicht festgelegt |
| "1" | Gas |
| "2" | Flüssigkeit |
| "3" | Feststoff |

Ein Material ohne festgelegten Aggregatzustand wird als Fluid behandelt, wenn es die Eigenschaft `prop-dynamic_viscosity` besitzt, andernfalls als Feststoff.

## 4. Property-Objekt

### 4.1 Felder des Property-Objekts

| Feld | Typ | Pflicht | Beschreibung |
|------|-----|---------|--------------|
| type | Zeichenkette | Ja | Kennung des Eigenschaftstyps, siehe [Eigenschaftstypen](#5-eigenschaftstypen) |
| keyType | Zeichenkette | Nein | Größe, von der die Werte abhängen. Immer `var-temperature`; dies gilt auch, wenn das Feld fehlt |
| table | Array | Ja | Array von Table-Entry-Objekten, mindestens eines |

Ein Material besitzt höchstens eine Eigenschaft jedes Typs. Kommt ein Typ mehrfach vor, wird der letzte verwendet.

### 4.2 Table-Entry-Objekt

| Feld | Typ | Pflicht | Beschreibung |
|------|-----|---------|--------------|
| key | Zahl | Ja | Temperatur in `K` |
| value | Zahl | Ja | Wert der Eigenschaft bei dieser Temperatur in den Einheiten des Eigenschaftstyps |

Beide Felder müssen JSON-Zahlen sein. Ein Eintrag mit einem fehlenden Feld oder mit einer als Zeichenkette gespeicherten Zahl wird übersprungen.

Die Tabelle wird wie folgt ausgewertet:

- Eine Tabelle mit einem einzigen Eintrag stellt einen konstanten Wert dar. Der Schlüssel ist dann ohne Bedeutung, üblich ist `293.15 K`.
- Werte zwischen zwei Temperaturen werden linear interpoliert.
- Unterhalb der niedrigsten und oberhalb der höchsten Temperatur wird der Wert des nächstgelegenen Eintrags verwendet.
- Die Einträge können in beliebiger Reihenfolge stehen. Kommt eine Temperatur mehrfach vor, wird der letzte Eintrag verwendet.

## 5. Eigenschaftstypen

Die Einheiten sind durch den Eigenschaftstyp festgelegt und werden nicht in der Datei gespeichert. Werte müssen in die unten angegebenen Einheiten umgerechnet werden.

| Typ | Eigenschaft | Einheiten |
|-----|-------------|-----------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (akustischer Dämpfungsfaktor) | `1/s` |
| `prop-density` | Density (Dichte) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (dynamische Viskosität) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (elektrische Leitfähigkeit) | `S/m` |
| `prop-emissivity` | Emissivity (Emissionsgrad) | - |
| `prop-heat_capacity` | Heat capacity (Wärmekapazität) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (Elastizitätsmodul) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (Permeabilität für Fluide) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (Poissonzahl) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (Rayleigh-Koeffizient der Massendämpfung) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (Rayleigh-Koeffizient der Steifigkeitsdämpfung) | `s` |
| `prop-relative_permittivity` | Relative permittivity (relative Permittivität) | - |
| `prop-soubd_speed` | Speed of sound (Schallgeschwindigkeit) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (Wärmeleitfähigkeit) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (Wärmeausdehnungskoeffizient) | `1/K` |
| `prop-custom` | Custom (benutzerdefiniert) | - |

_Hinweis: Die Kennung der Schallgeschwindigkeit wird `prop-soubd_speed` geschrieben. Diese Schreibweise ist Teil des Dateiformats, `prop-sound_speed` wird nicht erkannt._

## 6. Eigenschaften nach Problemtyp

Ein Material kann für einen Problemtyp verwendet werden, wenn es alle dafür erforderlichen Eigenschaften besitzt.

| Problemtyp | Erforderliche Eigenschaften | Optionale Eigenschaften |
|------------|-----------------------------|-------------------------|
| Acoustics (Akustik) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (Schadstoffausbreitung) | `prop-density` | |
| Electro-statics (Elektrostatik) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (inkompressible viskose Strömung) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (Wärmeübertragung in Fluiden) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (Wärmeübertragung) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (Spannungsanalyse) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (Modalanalyse) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (Strömung durch poröse Medien) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (Akustik) benötigt zusätzlich zur Dichte entweder `prop-soubd_speed` oder `prop-modulus_of_elasticity`.

Magneto-statics (Magnetostatik), Radiative heat transfer (Wärmeübertragung durch Strahlung) und Mesh reconstruction (Netzrekonstruktion) definieren keine eigenen Materialeigenschaften.

## 7. Beispiel

Nachfolgend ein Beispiel für flüssiges Wasser mit temperaturabhängiger Dichte und konstanter Wärmekapazität:

```json
{
    "id": "4e28b000-0c04-434a-9382-792ea3543316",
    "name": "Water",
    "state": "2",
    "properties": [
        {
            "type": "prop-density",
            "keyType": "var-temperature",
            "table": [
                { "key": 273.15, "value": 999.8 },
                { "key": 293.15, "value": 998.2 },
                { "key": 373.15, "value": 958.4 }
            ]
        },
        {
            "type": "prop-heat_capacity",
            "keyType": "var-temperature",
            "table": [
                { "key": 293.15, "value": 4182 }
            ]
        }
    ]
}
```

## 8. Hinweise zur Implementierung

**ID-Format:** Kennungen verwenden das UUID-Format ohne geschweifte Klammern (z. B. "4e28b000-0c04-434a-9382-792ea3543316"). Eine Zeichenkette, die keine gültige UUID ist, wird nicht durch eine erzeugte ersetzt; lassen Sie `id` in diesem Fall weg.

**Dateiname:** In der Materialdatenbank ist jede Datei nach der Material-ID benannt (`<id>.json`). Eine Datei mit einem anderen Namen wird beim Laden der Datenbank umbenannt. Existiert bereits eine Datei mit diesem Namen, bleibt sie erhalten und die andere wird entfernt; eine kopierte Datei muss daher eine neue `id` erhalten.

**Unbekannter Inhalt:** Unbekannte Schlüssel werden ignoriert und gehen beim Speichern des Materials verloren. Ein unbekannter Eigenschaftstyp wird nicht als Fehler gemeldet, die Eigenschaft ist jedoch nicht verwendbar.

**Leere Tabellen:** Eine Eigenschaft mit leerer Tabelle ist ungültig. Lassen Sie die gesamte Eigenschaft weg, wenn ihr Wert nicht bekannt ist.

**Reihenfolge der Schlüssel:** Die Reihenfolge der Schlüssel ist ohne Bedeutung. Die Anwendung schreibt sie in alphabetischer Reihenfolge.
