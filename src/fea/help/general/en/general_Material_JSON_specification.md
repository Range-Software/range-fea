# Material JSON File Specification

## 1. Overview

This document describes the JSON file format used to store materials. One file holds one material: its identification, its state of matter and a list of material properties. Each property is a table of values given as a function of temperature.

The files use the `.json` extension and UTF-8 encoding.

## 2. Top-Level Structure

The JSON file contains a single Material object with the following keys:

| Key | Type | Required | Description |
|-----|------|----------|-------------|
| id | String (UUID) | No | Unique identifier of the material. A new one is generated if left out |
| name | String | Yes | Material name shown in the application (e.g., "Steel S355") |
| state | String | No | State of matter, see [Material State](#3-material-state). Unspecified if left out |
| properties | Array | Yes | Array of Property objects |

The file carries no format version.

## 3. Material State

The state is a number **stored as a string**. A plain JSON number (`3` instead of `"3"`) is ignored and the state remains unspecified.

| Value | Description |
|-------|-------------|
| "0" | Unspecified |
| "1" | Gas |
| "2" | Liquid |
| "3" | Solid |

A material with unspecified state is treated as a fluid if it has the `prop-dynamic_viscosity` property, otherwise as a solid.

## 4. Property Object

### 4.1 Property Fields

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| type | String | Yes | Property type identifier, see [Property Types](#5-property-types) |
| keyType | String | No | Quantity the values depend on. Always `var-temperature`, which is also used if left out |
| table | Array | Yes | Array of Table Entry objects, at least one |

A material holds at most one property of each type. If a type is repeated, the last one is used.

### 4.2 Table Entry Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| key | Number | Yes | Temperature in `K` |
| value | Number | Yes | Property value at that temperature, in the units of the property type |

Both fields must be JSON numbers. An entry with a missing field or with a number stored as a string is skipped.

The table is evaluated as follows:

- A table with a single entry represents a constant value. The key is then not significant, `293.15 K` is used by convention.
- Values between two temperatures are linearly interpolated.
- Below the lowest and above the highest temperature the value of the nearest entry is used.
- Entries may be listed in any order. If a temperature is repeated, the last entry is used.

## 5. Property Types

Units are given by the property type and are not stored in the file. Values must be converted to the units below.

| Type | Property | Units |
|------|----------|-------|
| `prop-acoustic_damping_factor` | Acoustic damping factor | `1/s` |
| `prop-density` | Density | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity | `S/m` |
| `prop-emissivity` | Emissivity | - |
| `prop-heat_capacity` | Heat capacity | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids | `m^2` |
| `prop-poisson_ratio` | Poisson ratio | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient | `s` |
| `prop-relative_permittivity` | Relative permittivity | - |
| `prop-soubd_speed` | Speed of sound | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient | `1/K` |
| `prop-custom` | Custom | - |

_Note: The identifier of the speed of sound is spelled `prop-soubd_speed`. The spelling is part of the file format, `prop-sound_speed` is not recognized._

## 6. Properties by Problem Type

A material can be used for a problem type if it has all of its required properties.

| Problem type | Required properties | Optional properties |
|--------------|---------------------|---------------------|
| Acoustics | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion | `prop-density` | |
| Electro-statics | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics needs either `prop-soubd_speed` or `prop-modulus_of_elasticity` in addition to the density.

Magneto-statics, Radiative heat transfer and Mesh reconstruction define no material properties of their own.

## 7. Example

Below is an example of liquid water with a temperature dependent density and a constant heat capacity:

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

## 8. Implementation Notes

**ID Format:** Identifiers use the UUID format without braces (e.g., "4e28b000-0c04-434a-9382-792ea3543316"). A string which is not a valid UUID is not replaced by a generated one, leave the `id` out instead.

**File Name:** In the material database each file is named after the material ID (`<id>.json`). A file with a different name is renamed when the database is loaded. If a file with that name already exists, it is kept and the other one is removed, so a copied file must be given a new `id`.

**Unknown Content:** Unknown keys are ignored and are lost when the material is saved. An unknown property type is not reported as an error, but the property is not usable.

**Empty Tables:** A property with an empty table is invalid. Leave the whole property out if its value is not known.

**Key Order:** The order of keys is not significant. The application writes them in alphabetical order.
