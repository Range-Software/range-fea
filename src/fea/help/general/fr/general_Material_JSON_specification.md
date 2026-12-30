# Spécification du fichier JSON de matériau

## 1. Présentation

Ce document décrit le format de fichier JSON utilisé pour stocker les matériaux. Un fichier contient un matériau : son identification, son état physique et une liste de propriétés de matériau. Chaque propriété est un tableau de valeurs données en fonction de la température.

Les fichiers utilisent l'extension `.json` et l'encodage UTF-8.

## 2. Structure de premier niveau

Le fichier JSON contient un seul objet Material avec les clés suivantes :

| Clé | Type | Obligatoire | Description |
|-----|------|-------------|-------------|
| id | Chaîne (UUID) | Non | Identifiant unique du matériau. S'il est omis, un nouvel identifiant est généré |
| name | Chaîne | Oui | Nom du matériau affiché dans l'application (par ex. "Steel S355") |
| state | Chaîne | Non | État physique, voir [État du matériau](#3-état-du-matériau). Non spécifié s'il est omis |
| properties | Tableau | Oui | Tableau d'objets Property |

Le fichier ne contient pas de version du format.

## 3. État du matériau

L'état est un nombre **stocké sous forme de chaîne**. Un simple nombre JSON (`3` au lieu de `"3"`) est ignoré et l'état reste non spécifié.

| Valeur | Description |
|--------|-------------|
| "0" | Non spécifié |
| "1" | Gaz |
| "2" | Liquide |
| "3" | Solide |

Un matériau dont l'état n'est pas spécifié est traité comme un fluide s'il possède la propriété `prop-dynamic_viscosity`, sinon comme un solide.

## 4. Objet Property (Propriété)

### 4.1 Champs de l'objet Property

| Champ | Type | Obligatoire | Description |
|-------|------|-------------|-------------|
| type | Chaîne | Oui | Identifiant du type de propriété, voir [Types de propriétés](#5-types-de-propriétés) |
| keyType | Chaîne | Non | Grandeur dont dépendent les valeurs. Toujours `var-temperature`, également utilisé si le champ est omis |
| table | Tableau | Oui | Tableau d'objets Table Entry, au moins un |

Un matériau contient au plus une propriété de chaque type. Si un type est répété, la dernière propriété est utilisée.

### 4.2 Objet Table Entry (Entrée du tableau)

| Champ | Type | Obligatoire | Description |
|-------|------|-------------|-------------|
| key | Nombre | Oui | Température en `K` |
| value | Nombre | Oui | Valeur de la propriété à cette température, dans les unités du type de propriété |

Les deux champs doivent être des nombres JSON. Une entrée dont un champ est absent ou dont un nombre est stocké sous forme de chaîne est ignorée.

Le tableau est évalué comme suit :

- Un tableau à une seule entrée représente une valeur constante. La clé n'a alors pas d'importance ; par convention, on utilise `293.15 K`.
- Les valeurs entre deux températures sont interpolées linéairement.
- En dessous de la température la plus basse et au-dessus de la plus élevée, la valeur de l'entrée la plus proche est utilisée.
- Les entrées peuvent être données dans n'importe quel ordre. Si une température est répétée, la dernière entrée est utilisée.

## 5. Types de propriétés

Les unités sont déterminées par le type de propriété et ne sont pas stockées dans le fichier. Les valeurs doivent être converties dans les unités ci-dessous.

| Type | Propriété | Unités |
|------|-----------|--------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (facteur d'amortissement acoustique) | `1/s` |
| `prop-density` | Density (masse volumique) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (viscosité dynamique) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (conductivité électrique) | `S/m` |
| `prop-emissivity` | Emissivity (émissivité) | - |
| `prop-heat_capacity` | Heat capacity (capacité thermique) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (module d'élasticité) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (perméabilité aux fluides) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (coefficient de Poisson) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (coefficient de Rayleigh d'amortissement de masse) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (coefficient de Rayleigh d'amortissement de rigidité) | `s` |
| `prop-relative_permittivity` | Relative permittivity (permittivité relative) | - |
| `prop-soubd_speed` | Speed of sound (vitesse du son) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (conductivité thermique) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (coefficient de dilatation thermique) | `1/K` |
| `prop-custom` | Custom (personnalisée) | - |

_Remarque : l'identifiant de la vitesse du son s'écrit `prop-soubd_speed`. Cette orthographe fait partie du format de fichier ; `prop-sound_speed` n'est pas reconnu._

## 6. Propriétés par type de problème

Un matériau peut être utilisé pour un type de problème s'il possède toutes les propriétés requises par celui-ci.

| Type de problème | Propriétés requises | Propriétés facultatives |
|------------------|---------------------|-------------------------|
| Acoustics (acoustique) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (dispersion de contaminant) | `prop-density` | |
| Electro-statics (électrostatique) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (écoulement visqueux incompressible) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (transfert de chaleur dans les fluides) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (transfert de chaleur) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (analyse des contraintes) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (analyse modale) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (écoulement en milieu poreux) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (acoustique) nécessite `prop-soubd_speed` ou `prop-modulus_of_elasticity` en plus de la masse volumique.

Magneto-statics (magnétostatique), Radiative heat transfer (transfert de chaleur par rayonnement) et Mesh reconstruction (reconstruction du maillage) ne définissent aucune propriété de matériau propre.

## 7. Exemple

Voici un exemple d'eau liquide avec une masse volumique dépendant de la température et une capacité thermique constante :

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

## 8. Notes d'implémentation

**Format des ID :** Les identifiants utilisent le format UUID sans accolades (par ex. "4e28b000-0c04-434a-9382-792ea3543316"). Une chaîne qui n'est pas un UUID valide n'est pas remplacée par un identifiant généré ; dans ce cas, omettez `id`.

**Nom du fichier :** Dans la base de données des matériaux, chaque fichier porte le nom de l'ID du matériau (`<id>.json`). Un fichier portant un autre nom est renommé au chargement de la base de données. Si un fichier portant ce nom existe déjà, il est conservé et l'autre est supprimé ; un fichier copié doit donc recevoir un nouvel `id`.

**Contenu inconnu :** Les clés inconnues sont ignorées et perdues à l'enregistrement du matériau. Un type de propriété inconnu n'est pas signalé comme une erreur, mais la propriété n'est pas utilisable.

**Tableaux vides :** Une propriété dont le tableau est vide n'est pas valide. Omettez toute la propriété si sa valeur n'est pas connue.

**Ordre des clés :** L'ordre des clés n'a pas d'importance. L'application les écrit par ordre alphabétique.
