# Especificación del archivo JSON de material

## 1. Descripción general

Este documento describe el formato de archivo JSON utilizado para almacenar materiales. Un archivo contiene un material: su identificación, su estado de agregación y una lista de propiedades del material. Cada propiedad es una tabla de valores en función de la temperatura.

Los archivos usan la extensión `.json` y la codificación UTF-8.

## 2. Estructura de nivel superior

El archivo JSON contiene un único objeto Material con las siguientes claves:

| Clave | Tipo | Obligatorio | Descripción |
|-------|------|-------------|-------------|
| id | Cadena (UUID) | No | Identificador único del material. Si se omite, se genera uno nuevo |
| name | Cadena | Sí | Nombre del material mostrado en la aplicación (p. ej., "Steel S355") |
| state | Cadena | No | Estado de agregación, véase [Estado del material](#3-estado-del-material). Sin especificar si se omite |
| properties | Array | Sí | Array de objetos Property |

El archivo no contiene la versión del formato.

## 3. Estado del material

El estado es un número **almacenado como cadena**. Un número JSON simple (`3` en lugar de `"3"`) se ignora y el estado queda sin especificar.

| Valor | Descripción |
|-------|-------------|
| "0" | Sin especificar |
| "1" | Gas |
| "2" | Líquido |
| "3" | Sólido |

Un material con estado sin especificar se trata como fluido si tiene la propiedad `prop-dynamic_viscosity`; en caso contrario, como sólido.

## 4. Objeto Property (Propiedad)

### 4.1 Campos del objeto Property

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|-------------|-------------|
| type | Cadena | Sí | Identificador del tipo de propiedad, véase [Tipos de propiedades](#5-tipos-de-propiedades) |
| keyType | Cadena | No | Magnitud de la que dependen los valores. Siempre `var-temperature`, que también se usa si se omite |
| table | Array | Sí | Array de objetos Table Entry, al menos uno |

Un material contiene como máximo una propiedad de cada tipo. Si un tipo se repite, se usa la última.

### 4.2 Objeto Table Entry (Entrada de la tabla)

| Campo | Tipo | Obligatorio | Descripción |
|-------|------|-------------|-------------|
| key | Número | Sí | Temperatura en `K` |
| value | Número | Sí | Valor de la propiedad a esa temperatura, en las unidades del tipo de propiedad |

Ambos campos deben ser números JSON. Una entrada a la que le falta un campo o que contiene un número almacenado como cadena se omite.

La tabla se evalúa de la siguiente manera:

- Una tabla con una sola entrada representa un valor constante. En ese caso la clave no es significativa; por convención se usa `293.15 K`.
- Los valores entre dos temperaturas se interpolan linealmente.
- Por debajo de la temperatura más baja y por encima de la más alta se usa el valor de la entrada más cercana.
- Las entradas pueden aparecer en cualquier orden. Si una temperatura se repite, se usa la última entrada.

## 5. Tipos de propiedades

Las unidades vienen dadas por el tipo de propiedad y no se almacenan en el archivo. Los valores deben convertirse a las unidades indicadas a continuación.

| Tipo | Propiedad | Unidades |
|------|-----------|----------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (factor de amortiguamiento acústico) | `1/s` |
| `prop-density` | Density (densidad) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (viscosidad dinámica) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (conductividad eléctrica) | `S/m` |
| `prop-emissivity` | Emissivity (emisividad) | - |
| `prop-heat_capacity` | Heat capacity (capacidad calorífica) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (módulo de elasticidad) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (permeabilidad a fluidos) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (coeficiente de Poisson) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (coeficiente de Rayleigh de amortiguamiento de masa) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (coeficiente de Rayleigh de amortiguamiento de rigidez) | `s` |
| `prop-relative_permittivity` | Relative permittivity (permitividad relativa) | - |
| `prop-soubd_speed` | Speed of sound (velocidad del sonido) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (conductividad térmica) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (coeficiente de dilatación térmica) | `1/K` |
| `prop-custom` | Custom (personalizada) | - |

_Nota: el identificador de la velocidad del sonido se escribe `prop-soubd_speed`. Esta grafía forma parte del formato de archivo; `prop-sound_speed` no se reconoce._

## 6. Propiedades por tipo de problema

Un material se puede usar para un tipo de problema si tiene todas las propiedades que este requiere.

| Tipo de problema | Propiedades requeridas | Propiedades opcionales |
|------------------|------------------------|------------------------|
| Acoustics (acústica) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (dispersión de contaminantes) | `prop-density` | |
| Electro-statics (electrostática) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (flujo viscoso incompresible) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (transferencia de calor en fluidos) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (transferencia de calor) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (análisis de tensiones) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (análisis modal) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (flujo a través de medios porosos) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (acústica) necesita `prop-soubd_speed` o `prop-modulus_of_elasticity`, además de la densidad.

Magneto-statics (magnetostática), Radiative heat transfer (transferencia de calor por radiación) y Mesh reconstruction (reconstrucción de malla) no definen propiedades de material propias.

## 7. Ejemplo

A continuación se muestra un ejemplo de agua líquida con una densidad dependiente de la temperatura y una capacidad calorífica constante:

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

## 8. Notas de implementación

**Formato de ID:** Los identificadores usan el formato UUID sin llaves (p. ej., "4e28b000-0c04-434a-9382-792ea3543316"). Una cadena que no es un UUID válido no se sustituye por uno generado; en ese caso, omita `id`.

**Nombre de archivo:** En la base de datos de materiales, cada archivo lleva el nombre del ID del material (`<id>.json`). Un archivo con otro nombre se renombra al cargar la base de datos. Si ya existe un archivo con ese nombre, este se conserva y el otro se elimina, por lo que a un archivo copiado se le debe asignar un nuevo `id`.

**Contenido desconocido:** Las claves desconocidas se ignoran y se pierden al guardar el material. Un tipo de propiedad desconocido no se notifica como error, pero la propiedad no se puede usar.

**Tablas vacías:** Una propiedad con una tabla vacía no es válida. Omita la propiedad completa si no se conoce su valor.

**Orden de las claves:** El orden de las claves no es significativo. La aplicación las escribe en orden alfabético.
