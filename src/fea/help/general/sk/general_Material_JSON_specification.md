# Špecifikácia JSON súboru materiálu

## 1. Prehľad

Tento dokument popisuje formát JSON súboru používaný na ukladanie materiálov. Jeden súbor obsahuje jeden materiál: jeho identifikáciu, skupenstvo a zoznam materiálových vlastností. Každá vlastnosť je tabuľka hodnôt zadaných v závislosti od teploty.

Súbory majú príponu `.json` a kódovanie UTF-8.

## 2. Štruktúra najvyššej úrovne

JSON súbor obsahuje jediný objekt Material s nasledujúcimi kľúčmi:

| Kľúč | Typ | Povinné | Popis |
|------|-----|---------|-------|
| id | Reťazec (UUID) | Nie | Jedinečný identifikátor materiálu. Ak nie je uvedený, vygeneruje sa nový |
| name | Reťazec | Áno | Názov materiálu zobrazený v aplikácii (napr. "Steel S355") |
| state | Reťazec | Nie | Skupenstvo, pozri [Skupenstvo materiálu](#3-skupenstvo-materiálu). Ak nie je uvedené, je neurčené |
| properties | Pole | Áno | Pole objektov Property |

Súbor neobsahuje verziu formátu.

## 3. Skupenstvo materiálu

Skupenstvo je číslo **uložené ako reťazec**. Obyčajné číslo JSON (`3` namiesto `"3"`) sa ignoruje a skupenstvo zostane neurčené.

| Hodnota | Popis |
|---------|-------|
| "0" | Neurčené |
| "1" | Plyn |
| "2" | Kvapalina |
| "3" | Pevná látka |

Materiál s neurčeným skupenstvom sa považuje za tekutinu, ak má vlastnosť `prop-dynamic_viscosity`, inak za pevnú látku.

## 4. Objekt Property (Vlastnosť)

### 4.1 Polia objektu Property

| Pole | Typ | Povinné | Popis |
|------|-----|---------|-------|
| type | Reťazec | Áno | Identifikátor typu vlastnosti, pozri [Typy vlastností](#5-typy-vlastností) |
| keyType | Reťazec | Nie | Veličina, od ktorej hodnoty závisia. Vždy `var-temperature`, čo sa použije aj vtedy, keď pole nie je uvedené |
| table | Pole | Áno | Pole objektov Table Entry, aspoň jeden |

Materiál má najviac jednu vlastnosť každého typu. Ak sa typ opakuje, použije sa posledný.

### 4.2 Objekt Table Entry (Položka tabuľky)

| Pole | Typ | Povinné | Popis |
|------|-----|---------|-------|
| key | Číslo | Áno | Teplota v `K` |
| value | Číslo | Áno | Hodnota vlastnosti pri tejto teplote v jednotkách daného typu vlastnosti |

Obe polia musia byť čísla JSON. Položka s chýbajúcim poľom alebo s číslom uloženým ako reťazec sa preskočí.

Tabuľka sa vyhodnocuje takto:

- Tabuľka s jedinou položkou predstavuje konštantnú hodnotu. Kľúč vtedy nie je podstatný, podľa zvyklosti sa používa `293.15 K`.
- Hodnoty medzi dvoma teplotami sa lineárne interpolujú.
- Pod najnižšou a nad najvyššou teplotou sa použije hodnota najbližšej položky.
- Položky môžu byť uvedené v ľubovoľnom poradí. Ak sa teplota opakuje, použije sa posledná položka.

## 5. Typy vlastností

Jednotky sú dané typom vlastnosti a do súboru sa neukladajú. Hodnoty je potrebné previesť na nižšie uvedené jednotky.

| Typ | Vlastnosť | Jednotky |
|-----|-----------|----------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (súčiniteľ akustického útlmu) | `1/s` |
| `prop-density` | Density (hustota) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (dynamická viskozita) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (elektrická vodivosť) | `S/m` |
| `prop-emissivity` | Emissivity (emisivita) | - |
| `prop-heat_capacity` | Heat capacity (tepelná kapacita) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (modul pružnosti) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (priepustnosť pre tekutiny) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (Poissonovo číslo) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (Rayleighov súčiniteľ hmotnostného tlmenia) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (Rayleighov súčiniteľ tuhostného tlmenia) | `s` |
| `prop-relative_permittivity` | Relative permittivity (relatívna permitivita) | - |
| `prop-soubd_speed` | Speed of sound (rýchlosť zvuku) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (tepelná vodivosť) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (súčiniteľ tepelnej rozťažnosti) | `1/K` |
| `prop-custom` | Custom (vlastná) | - |

_Poznámka: Identifikátor rýchlosti zvuku sa píše `prop-soubd_speed`. Tento zápis je súčasťou formátu súboru, `prop-sound_speed` nebude rozpoznaný._

## 6. Vlastnosti podľa typu úlohy

Materiál možno pre daný typ úlohy použiť, ak má všetky jeho povinné vlastnosti.

| Typ úlohy | Povinné vlastnosti | Voliteľné vlastnosti |
|-----------|--------------------|----------------------|
| Acoustics (akustika) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (šírenie kontaminantu) | `prop-density` | |
| Electro-statics (elektrostatika) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (nestlačiteľné viskózne prúdenie) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (prestup tepla v tekutinách) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (prestup tepla) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (analýza napätia) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (modálna analýza) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (prúdenie pórovitým prostredím) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (akustika) potrebuje okrem hustoty buď `prop-soubd_speed`, alebo `prop-modulus_of_elasticity`.

Magneto-statics (magnetostatika), Radiative heat transfer (prestup tepla žiarením) a Mesh reconstruction (rekonštrukcia siete) nedefinujú žiadne vlastné materiálové vlastnosti.

## 7. Príklad

Nižšie je uvedený príklad kvapalnej vody s teplotne závislou hustotou a konštantnou tepelnou kapacitou:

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

## 8. Implementačné poznámky

**Formát ID:** Identifikátory používajú formát UUID bez zložených zátvoriek (napr. "4e28b000-0c04-434a-9382-792ea3543316"). Reťazec, ktorý nie je platným UUID, sa nenahradí vygenerovaným; v takom prípade radšej `id` vynechajte.

**Názov súboru:** V databáze materiálov je každý súbor pomenovaný podľa ID materiálu (`<id>.json`). Súbor s iným názvom sa pri načítaní databázy premenuje. Ak súbor s týmto názvom už existuje, zostane zachovaný a druhý sa odstráni, skopírovanému súboru je preto potrebné prideliť nové `id`.

**Neznámy obsah:** Neznáme kľúče sa ignorujú a pri uložení materiálu sa stratia. Neznámy typ vlastnosti sa neohlási ako chyba, vlastnosť však nemožno použiť.

**Prázdne tabuľky:** Vlastnosť s prázdnou tabuľkou je neplatná. Ak hodnota vlastnosti nie je známa, vynechajte celú vlastnosť.

**Poradie kľúčov:** Na poradí kľúčov nezáleží. Aplikácia ich zapisuje v abecednom poradí.
