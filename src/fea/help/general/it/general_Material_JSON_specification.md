# Specifica del file JSON del materiale

## 1. Panoramica

Questo documento descrive il formato di file JSON usato per archiviare i materiali. Un file contiene un materiale: la sua identificazione, il suo stato di aggregazione e un elenco di proprietà del materiale. Ogni proprietà è una tabella di valori in funzione della temperatura.

I file usano l'estensione `.json` e la codifica UTF-8.

## 2. Struttura di primo livello

Il file JSON contiene un unico oggetto Material con le seguenti chiavi:

| Chiave | Tipo | Obbligatorio | Descrizione |
|--------|------|--------------|-------------|
| id | Stringa (UUID) | No | Identificatore univoco del materiale. Se omesso, ne viene generato uno nuovo |
| name | Stringa | Sì | Nome del materiale mostrato nell'applicazione (ad es. "Steel S355") |
| state | Stringa | No | Stato di aggregazione, vedere [Stato del materiale](#3-stato-del-materiale). Non specificato se omesso |
| properties | Array | Sì | Array di oggetti Property |

Il file non contiene la versione del formato.

## 3. Stato del materiale

Lo stato è un numero **memorizzato come stringa**. Un semplice numero JSON (`3` invece di `"3"`) viene ignorato e lo stato rimane non specificato.

| Valore | Descrizione |
|--------|-------------|
| "0" | Non specificato |
| "1" | Gas |
| "2" | Liquido |
| "3" | Solido |

Un materiale con stato non specificato è trattato come fluido se ha la proprietà `prop-dynamic_viscosity`, altrimenti come solido.

## 4. Oggetto Property (Proprietà)

### 4.1 Campi dell'oggetto Property

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|--------------|-------------|
| type | Stringa | Sì | Identificatore del tipo di proprietà, vedere [Tipi di proprietà](#5-tipi-di-proprietà) |
| keyType | Stringa | No | Grandezza da cui dipendono i valori. Sempre `var-temperature`, usato anche se il campo è omesso |
| table | Array | Sì | Array di oggetti Table Entry, almeno uno |

Un materiale contiene al massimo una proprietà di ciascun tipo. Se un tipo è ripetuto, viene usata l'ultima.

### 4.2 Oggetto Table Entry (Voce della tabella)

| Campo | Tipo | Obbligatorio | Descrizione |
|-------|------|--------------|-------------|
| key | Numero | Sì | Temperatura in `K` |
| value | Numero | Sì | Valore della proprietà a tale temperatura, nelle unità del tipo di proprietà |

Entrambi i campi devono essere numeri JSON. Una voce con un campo mancante o con un numero memorizzato come stringa viene ignorata.

La tabella viene valutata come segue:

- Una tabella con una sola voce rappresenta un valore costante. In tal caso la chiave non è significativa; per convenzione si usa `293.15 K`.
- I valori tra due temperature vengono interpolati linearmente.
- Al di sotto della temperatura più bassa e al di sopra di quella più alta viene usato il valore della voce più vicina.
- Le voci possono essere elencate in qualsiasi ordine. Se una temperatura è ripetuta, viene usata l'ultima voce.

## 5. Tipi di proprietà

Le unità sono determinate dal tipo di proprietà e non vengono memorizzate nel file. I valori devono essere convertiti nelle unità indicate di seguito.

| Tipo | Proprietà | Unità |
|------|-----------|-------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (fattore di smorzamento acustico) | `1/s` |
| `prop-density` | Density (densità) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (viscosità dinamica) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (conducibilità elettrica) | `S/m` |
| `prop-emissivity` | Emissivity (emissività) | - |
| `prop-heat_capacity` | Heat capacity (capacità termica) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (modulo di elasticità) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (permeabilità ai fluidi) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (coefficiente di Poisson) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (coefficiente di Rayleigh di smorzamento di massa) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (coefficiente di Rayleigh di smorzamento di rigidezza) | `s` |
| `prop-relative_permittivity` | Relative permittivity (permittività relativa) | - |
| `prop-soubd_speed` | Speed of sound (velocità del suono) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (conducibilità termica) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (coefficiente di dilatazione termica) | `1/K` |
| `prop-custom` | Custom (personalizzata) | - |

_Nota: l'identificatore della velocità del suono si scrive `prop-soubd_speed`. Questa grafia fa parte del formato del file; `prop-sound_speed` non viene riconosciuto._

## 6. Proprietà per tipo di problema

Un materiale può essere usato per un tipo di problema se possiede tutte le proprietà richieste.

| Tipo di problema | Proprietà richieste | Proprietà facoltative |
|------------------|---------------------|-----------------------|
| Acoustics (acustica) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (dispersione di contaminante) | `prop-density` | |
| Electro-statics (elettrostatica) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (flusso viscoso incomprimibile) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (trasmissione del calore nei fluidi) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (trasmissione del calore) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (analisi delle tensioni) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (analisi modale) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (flusso attraverso mezzi porosi) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (acustica) richiede `prop-soubd_speed` oppure `prop-modulus_of_elasticity`, oltre alla densità.

Magneto-statics (magnetostatica), Radiative heat transfer (trasmissione del calore per irraggiamento) e Mesh reconstruction (ricostruzione della mesh) non definiscono proprietà del materiale proprie.

## 7. Esempio

Di seguito è riportato un esempio di acqua liquida con densità dipendente dalla temperatura e capacità termica costante:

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

## 8. Note di implementazione

**Formato degli ID:** Gli identificatori usano il formato UUID senza parentesi graffe (ad es. "4e28b000-0c04-434a-9382-792ea3543316"). Una stringa che non è un UUID valido non viene sostituita da uno generato; in tal caso omettere `id`.

**Nome del file:** Nel database dei materiali ogni file prende il nome dall'ID del materiale (`<id>.json`). Un file con un nome diverso viene rinominato al caricamento del database. Se esiste già un file con quel nome, questo viene mantenuto e l'altro viene rimosso; a un file copiato occorre quindi assegnare un nuovo `id`.

**Contenuto sconosciuto:** Le chiavi sconosciute vengono ignorate e vanno perse al salvataggio del materiale. Un tipo di proprietà sconosciuto non viene segnalato come errore, ma la proprietà non è utilizzabile.

**Tabelle vuote:** Una proprietà con una tabella vuota non è valida. Omettere l'intera proprietà se il suo valore non è noto.

**Ordine delle chiavi:** L'ordine delle chiavi non è significativo. L'applicazione le scrive in ordine alfabetico.
