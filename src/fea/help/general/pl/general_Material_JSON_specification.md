# Specyfikacja pliku JSON materiału

## 1. Przegląd

Ten dokument opisuje format pliku JSON służący do przechowywania materiałów. Jeden plik zawiera jeden materiał: jego identyfikację, stan skupienia i listę właściwości materiałowych. Każda właściwość jest tabelą wartości podanych w funkcji temperatury.

Pliki mają rozszerzenie `.json` i kodowanie UTF-8.

## 2. Struktura najwyższego poziomu

Plik JSON zawiera jeden obiekt Material z następującymi kluczami:

| Klucz | Typ | Wymagane | Opis |
|-------|-----|----------|------|
| id | Ciąg znaków (UUID) | Nie | Unikalny identyfikator materiału. W razie pominięcia generowany jest nowy |
| name | Ciąg znaków | Tak | Nazwa materiału wyświetlana w aplikacji (np. "Steel S355") |
| state | Ciąg znaków | Nie | Stan skupienia, zobacz [Stan skupienia materiału](#3-stan-skupienia-materiału). W razie pominięcia nieokreślony |
| properties | Tablica | Tak | Tablica obiektów Property |

Plik nie zawiera wersji formatu.

## 3. Stan skupienia materiału

Stan skupienia jest liczbą **zapisaną jako ciąg znaków**. Zwykła liczba JSON (`3` zamiast `"3"`) jest ignorowana, a stan skupienia pozostaje nieokreślony.

| Wartość | Opis |
|---------|------|
| "0" | Nieokreślony |
| "1" | Gaz |
| "2" | Ciecz |
| "3" | Ciało stałe |

Materiał o nieokreślonym stanie skupienia jest traktowany jako płyn, jeśli ma właściwość `prop-dynamic_viscosity`, w przeciwnym razie jako ciało stałe.

## 4. Obiekt Property (Właściwość)

### 4.1 Pola obiektu Property

| Pole | Typ | Wymagane | Opis |
|------|-----|----------|------|
| type | Ciąg znaków | Tak | Identyfikator typu właściwości, zobacz [Typy właściwości](#5-typy-właściwości) |
| keyType | Ciąg znaków | Nie | Wielkość, od której zależą wartości. Zawsze `var-temperature`, używane także w razie pominięcia pola |
| table | Tablica | Tak | Tablica obiektów Table Entry, co najmniej jeden |

Materiał ma najwyżej jedną właściwość każdego typu. Jeśli typ się powtarza, używana jest ostatnia.

### 4.2 Obiekt Table Entry (Wpis tabeli)

| Pole | Typ | Wymagane | Opis |
|------|-----|----------|------|
| key | Liczba | Tak | Temperatura w `K` |
| value | Liczba | Tak | Wartość właściwości w tej temperaturze, w jednostkach danego typu właściwości |

Oba pola muszą być liczbami JSON. Wpis z brakującym polem lub z liczbą zapisaną jako ciąg znaków jest pomijany.

Tabela jest interpretowana następująco:

- Tabela z jednym wpisem oznacza wartość stałą. Klucz nie ma wtedy znaczenia, zwyczajowo używa się `293.15 K`.
- Wartości pomiędzy dwiema temperaturami są interpolowane liniowo.
- Poniżej najniższej i powyżej najwyższej temperatury używana jest wartość najbliższego wpisu.
- Wpisy mogą być podane w dowolnej kolejności. Jeśli temperatura się powtarza, używany jest ostatni wpis.

## 5. Typy właściwości

Jednostki wynikają z typu właściwości i nie są zapisywane w pliku. Wartości należy przeliczyć na jednostki podane poniżej.

| Typ | Właściwość | Jednostki |
|-----|------------|-----------|
| `prop-acoustic_damping_factor` | Acoustic damping factor (współczynnik tłumienia akustycznego) | `1/s` |
| `prop-density` | Density (gęstość) | `kg/m^3` |
| `prop-dynamic_viscosity` | Dynamic viscosity (lepkość dynamiczna) | `kg/(m*s)` |
| `prop-electrical_conductivity` | Electrical conductivity (przewodność elektryczna) | `S/m` |
| `prop-emissivity` | Emissivity (emisyjność) | - |
| `prop-heat_capacity` | Heat capacity (pojemność cieplna) | `J/(kg*K)` |
| `prop-modulus_of_elasticity` | Modulus of elasticity (moduł sprężystości) | `Pa` |
| `prop-permeability_to_fluids` | Permeability to fluids (przepuszczalność dla płynów) | `m^2` |
| `prop-poisson_ratio` | Poisson ratio (współczynnik Poissona) | - |
| `prop-rayleigh_mass_damping` | Rayleigh mass damping coefficient (współczynnik Rayleigha tłumienia masowego) | `1/s` |
| `prop-rayleigh_stiffness_damping` | Rayleigh stiffness damping coefficient (współczynnik Rayleigha tłumienia sztywnościowego) | `s` |
| `prop-relative_permittivity` | Relative permittivity (przenikalność względna) | - |
| `prop-soubd_speed` | Speed of sound (prędkość dźwięku) | `m/s` |
| `prop-thermal_conductivity` | Thermal conductivity (przewodność cieplna) | `W/(m*K)` |
| `prop-thermal_expansion_coefficient` | Thermal expansion coefficient (współczynnik rozszerzalności cieplnej) | `1/K` |
| `prop-custom` | Custom (własna) | - |

_Uwaga: Identyfikator prędkości dźwięku zapisuje się jako `prop-soubd_speed`. Ta pisownia jest częścią formatu pliku, `prop-sound_speed` nie jest rozpoznawany._

## 6. Właściwości według typu problemu

Materiału można użyć dla danego typu problemu, jeśli ma wszystkie wymagane przez niego właściwości.

| Typ problemu | Wymagane właściwości | Opcjonalne właściwości |
|--------------|----------------------|------------------------|
| Acoustics (akustyka) | `prop-density` | `prop-acoustic_damping_factor`, `prop-modulus_of_elasticity`, `prop-soubd_speed` |
| Contaminant dispersion (rozprzestrzenianie zanieczyszczeń) | `prop-density` | |
| Electro-statics (elektrostatyka) | `prop-density`, `prop-electrical_conductivity`, `prop-relative_permittivity` | |
| Incompressible viscous flow (nieściśliwy przepływ lepki) | `prop-density`, `prop-dynamic_viscosity` | |
| Heat transfer in fluids (wymiana ciepła w płynach) | `prop-density`, `prop-dynamic_viscosity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Heat transfer (wymiana ciepła) | `prop-density`, `prop-emissivity`, `prop-heat_capacity`, `prop-thermal_conductivity` | |
| Stress analysis (analiza naprężeń) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | `prop-rayleigh_mass_damping`, `prop-rayleigh_stiffness_damping` |
| Modal analysis (analiza modalna) | `prop-density`, `prop-modulus_of_elasticity`, `prop-poisson_ratio`, `prop-thermal_expansion_coefficient` | |
| Flow through porous media (przepływ przez ośrodek porowaty) | `prop-density`, `prop-dynamic_viscosity`, `prop-permeability_to_fluids` | |

Acoustics (akustyka) wymaga oprócz gęstości także `prop-soubd_speed` albo `prop-modulus_of_elasticity`.

Magneto-statics (magnetostatyka), Radiative heat transfer (wymiana ciepła przez promieniowanie) i Mesh reconstruction (rekonstrukcja siatki) nie definiują własnych właściwości materiałowych.

## 7. Przykład

Poniżej znajduje się przykład ciekłej wody o gęstości zależnej od temperatury i stałej pojemności cieplnej:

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

## 8. Uwagi dotyczące implementacji

**Format ID:** Identyfikatory używają formatu UUID bez nawiasów klamrowych (np. "4e28b000-0c04-434a-9382-792ea3543316"). Ciąg znaków, który nie jest prawidłowym UUID, nie jest zastępowany wygenerowanym; w takim przypadku należy pominąć `id`.

**Nazwa pliku:** W bazie materiałów każdy plik ma nazwę zgodną z ID materiału (`<id>.json`). Plik o innej nazwie zostaje przemianowany podczas wczytywania bazy. Jeśli plik o tej nazwie już istnieje, zostaje zachowany, a drugi jest usuwany, dlatego skopiowanemu plikowi trzeba nadać nowe `id`.

**Nieznana zawartość:** Nieznane klucze są ignorowane i zostają utracone podczas zapisywania materiału. Nieznany typ właściwości nie jest zgłaszany jako błąd, ale właściwości nie można użyć.

**Puste tabele:** Właściwość z pustą tabelą jest nieprawidłowa. Jeśli wartość właściwości nie jest znana, należy pominąć całą właściwość.

**Kolejność kluczy:** Kolejność kluczy nie ma znaczenia. Aplikacja zapisuje je w kolejności alfabetycznej.
