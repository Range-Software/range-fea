# Specifikace souboru JSON materiálu

## 1. Přehled

Tento dokument popisuje formát souboru JSON, který se používá k ukládání materiálů. Jeden soubor obsahuje jeden materiál: jeho identifikaci, skupenství a seznam materiálových vlastností. Každá vlastnost je tabulka hodnot zadaných v závislosti na teplotě.

Soubory mají příponu `.json` a kódování UTF-8.

## 2. Struktura nejvyšší úrovně

Soubor JSON obsahuje jediný objekt Material s následujícími klíči:

| Klíč | Typ | Povinné | Popis |
|------|-----|---------|-------|
| id | Řetězec (UUID) | Ne | Jedinečný identifikátor materiálu. Není-li uveden, vygeneruje se nový |
| name | Řetězec | Ano | Název materiálu zobrazený v aplikaci (např. "Steel S355") |
| state | Řetězec | Ne | Skupenství, viz [Skupenství materiálu](#3-skupenství-materiálu). Není-li uvedeno, je neurčené |
| properties | Pole | Ano | Pole objektů Property |

Soubor neobsahuje verzi formátu.

## 3. Skupenství materiálu

Skupenství je číslo **uložené jako řetězec**. Obyčejné číslo JSON (`3` místo `"3"`) se ignoruje a skupenství zůstane neurčené.

| Hodnota | Popis |
|---------|-------|
| "0" | Neurčené |
| "1" | Plyn |
| "2" | Kapalina |
| "3" | Pevná látka |

Materiál s neurčeným skupenstvím se považuje za tekutinu, pokud má vlastnost `prop-dynamic_viscosity`, jinak za pevnou látku.

## 4. Objekt Property (Vlastnost)

### 4.1 Pole objektu Property

| Pole | Typ | Povinné | Popis |
|------|-----|---------|-------|
| type | Řetězec | Ano | Identifikátor typu vlastnosti, viz [Typy vlastností](#5-typy-vlastností) |
| keyType | Řetězec | Ne | Veličina, na které hodnoty závisí. Vždy `var-temperature`, což se použije i v případě, že pole není uvedeno |
| table | Pole | Ano | Pole objektů Table Entry, alespoň jeden |

Materiál má nejvýše jednu vlastnost každého typu. Pokud se typ opakuje, použije se poslední.

### 4.2 Objekt Table Entry (Položka tabulky)

| Pole | Typ | Povinné | Popis |
|------|-----|---------|-------|
| key | Číslo | Ano | Teplota v `K` |
| value | Číslo | Ano | Hodnota vlastnosti při této teplotě v jednotkách daného typu vlastnosti |

Obě pole musí být čísla JSON. Položka s chybějícím polem nebo s číslem uloženým jako řetězec se přeskočí.

Tabulka se vyhodnocuje takto:

- Tabulka s jedinou položkou představuje konstantní hodnotu. Klíč pak není podstatný, podle zvyklosti se používá `293.15 K`.
- Hodnoty mezi dvěma teplotami se lineárně interpolují.
- Pod nejnižší a nad nejvyšší teplotou se použije hodnota nejbližší položky.
- Položky mohou být uvedeny v libovolném pořadí. Pokud se teplota opakuje, použije se poslední položka.

## 5. Typy vlastností

Jednotky jsou dány typem vlastnosti a do souboru se neukládají. Hodnoty je nutné převést na níže uvedené jednotky.

| Typ | Vlastnost | Jednotky |
|-----|-----------|----------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (součinitel akustického útlumu) | `1/s` |
| `prop-density` | Density (hustota) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (dynamická viskozita) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (elektrická vodivost) | `S/m` |
| `prop-emissivity` | Emissivity (emisivita) | - |
| `prop-heat_capacity` | Heat capacity (tepelná kapacita) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (modul pružnosti) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (propustnost pro tekutiny) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (Poissonovo číslo) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (Rayleighův součinitel hmotnostního tlumení) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (Rayleighův součinitel tuhostního tlumení) | `s` |
| `prop-relative_permittivity` | Relative permittivity (relativní permitivita) | - |
| `prop-soubd_speed` | Speed of sound (rychlost zvuku) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (tepelná vodivost) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (součinitel tepelné roztažnosti) | `1/K` |
| `prop-custom` | Custom (vlastní) | - |

_Poznámka: Identifikátor rychlosti zvuku se píše `prop-soubd_speed`. Tento zápis je součástí formátu souboru, `prop-sound_speed` nebude rozpoznán._

## 6. Vlastnosti podle typu úlohy

Materiál lze pro daný typ úlohy použít, pokud má všechny jeho povinné vlastnosti.

| Typ úlohy | Povinné vlastnosti | Volitelné vlastnosti |
|-----------|--------------------|----------------------|
| Acoustics (akustika) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (šíření kontaminantu) | `prop-density` | |
| Electro-statics (elektrostatika) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (nestlačitelné viskózní proudění) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (přenos tepla v tekutinách) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (přenos tepla) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (analýza napětí) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (modální analýza) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (proudění porézním prostředím) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (akustika) potřebuje kromě hustoty buď `prop-soubd_speed`, nebo `prop-modulus_of_elasticity`.

Magneto-statics (magnetostatika), Radiative heat transfer (přenos tepla zářením) a Mesh reconstruction (rekonstrukce sítě) nedefinují žádné vlastní materiálové vlastnosti.

## 7. Příklad

Níže je uveden příklad kapalné vody s teplotně závislou hustotou a konstantní tepelnou kapacitou:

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

## 8. Poznámky k implementaci

**Formát ID:** Identifikátory používají formát UUID bez složených závorek (např. "4e28b000-0c04-434a-9382-792ea3543316"). Řetězec, který není platným UUID, se nenahradí vygenerovaným; v takovém případě raději `id` vynechejte.

**Název souboru:** V databázi materiálů je každý soubor pojmenován podle ID materiálu (`<id>.json`). Soubor s jiným názvem se při načtení databáze přejmenuje. Pokud soubor s tímto názvem již existuje, zůstane zachován a druhý se odstraní, zkopírovanému souboru je proto nutné přidělit nové `id`.

**Neznámý obsah:** Neznámé klíče se ignorují a při uložení materiálu se ztratí. Neznámý typ vlastnosti se neohlásí jako chyba, vlastnost však nelze použít.

**Prázdné tabulky:** Vlastnost s prázdnou tabulkou je neplatná. Není-li hodnota vlastnosti známa, vynechejte celou vlastnost.

**Pořadí klíčů:** Na pořadí klíčů nezáleží. Aplikace je zapisuje v abecedním pořadí.
