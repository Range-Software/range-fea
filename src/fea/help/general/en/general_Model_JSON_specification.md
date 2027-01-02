# Model JSON File Specification

## 1. Overview

This document describes the JSON format of a model. One JSON object holds one model: its mesh, its entities with materials and conditions, the setup of the problem to solve and the computed results.

Files have the extension `.json` and UTF-8 encoding.

_Note: The application saves new models in this format. Models can also be saved in the `.rbm` (binary) and `.ram` (text) files, which are smaller and faster to read: select "Range model files" in the save dialog and give the file name the extension `.rbm` or `.ram`. A model opened from such a file is saved in its original format._

## 2. Top-Level Structure

The JSON file contains a single Model object with the following keys:

| Key | Type | Description |
|-----|------|-------------|
| name | String | Model name |
| description | String | Model description |
| nodes | Array | Array of Node objects, see [Mesh](#4-mesh) |
| elements | Array | Array of Element objects |
| points | Array | Array of Point objects, see [Entities](#5-entities) |
| lines | Array | Array of Line objects |
| surfaces | Array | Array of Surface objects |
| volumes | Array | Array of Volume objects |
| vectorFields | Array | Array of Vector Field objects, see [Post-Processing Entities](#7-post-processing-entities) |
| scalarFields | Array | Array of Scalar Field objects |
| streamLines | Array | Array of Stream Line objects |
| cuts | Array | Array of Cut objects |
| isos | Array | Array of Iso objects |
| data | Object | Model display data with a single Boolean field `selected` |
| problem | Problem Object | Problem setup, see [Problem](#8-problem) |
| results | Results Object | Computed results, see [Results](#9-results) |
| surfaceNeighbors | Array | Neighbors of surface elements, see [Element Neighbors](#43-element-neighbors) |
| volumeNeighbors | Array | Neighbors of volume elements |

The file carries no format version.

## 3. Conventions

**Optional keys:** A key which is left out, or which has a value of a different type, keeps its default value. Only `nodes` and `elements` must be always present. Fields marked as required in the tables below are those without which the object is not usable.

**Indices:** Nodes, elements and entities have no identifier of their own. They are referenced by their position in the array, starting from 0.

**Vector:** An array of exactly 3 numbers `[x, y, z]`.

**Numbers which are not finite:** JSON cannot represent them, they are stored as strings "nan", "inf" and "-inf".

**Integers:** Counts and indices must be whole numbers which are not negative. If a single item of an array of indices is invalid, the whole array is ignored.

**Units:** All values are in SI units, coordinates are in `m`.

**Numeric codes:** Some options are stored as numbers, not as names. An unknown code is ignored and the default is used.

## 4. Mesh

### 4.1 Node Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| x | Number | Yes | X coordinate in `m` |
| y | Number | Yes | Y coordinate in `m` |
| z | Number | Yes | Z coordinate in `m` |

### 4.2 Element Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| type | String | Yes | Element type, see the table below |
| nodeIDs | Array\<Integer\> | Yes | Indices of the element nodes, their number must match the element type |

| Type | Entity | Nodes | Description |
|------|--------|-------|-------------|
| `elem-point` | Point | 1 | Point |
| `elem-truss1` | Line | 2 | Linear line |
| `elem-truss2` | Line | 3 | Quadratic line: two ends and the middle |
| `elem-triangle1` | Surface | 3 | Linear triangle |
| `elem-triangle2` | Surface | 6 | Quadratic triangle: three corners and middles of edges 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Surface | 4 | Linear quadrilateral |
| `elem-tetrahedron1` | Volume | 4 | Linear tetrahedron |
| `elem-tetrahedron2` | Volume | 10 | Quadratic tetrahedron: four corners and middles of edges 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

The identifiers `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` and `elem-hexahedron1` are reserved for elements which are not implemented.

_Note: The identifier of the linear quadrilateral is spelled `elem-1uadrilateral1`. The spelling is part of the file format, `elem-quadrilateral1` is not recognized._

### 4.3 Element Neighbors

`surfaceNeighbors` and `volumeNeighbors` hold one array of element indices for each element of the model, in the order of `elements`. Elements of other kinds have an empty array. Two elements are neighbors if they share an edge (surface elements) or a face (volume elements).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Both keys can be left out, neighbors are then calculated when the file is opened. The same applies if the lists do not match the elements.

## 5. Entities

### 5.1 Common Fields

All entities, including the post-processing ones, have these fields:

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| name | String | No | Entity name |
| data | Display Data Object | No | Display properties |

### 5.2 Point, Line, Surface and Volume Object

These entities consist of elements. In addition to the common fields they have:

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| elementIDs | Array\<Integer\> | Yes | Indices of the elements which form the entity |
| material | Material Object | No | Material, see [Material JSON file specification](general_Material_JSON_specification.md) |
| boundaryConditions | Array | No | Array of Boundary Condition objects |
| initialConditions | Array | No | Array of Initial Condition objects |
| environmentConditions | Array | No | Array of Environment Condition objects |

An entity holds at most one condition of each type. If a type is repeated, the last one is used.

If `environmentConditions` is left out, the entity gets the default gravitational acceleration and temperature. An empty array means no environment conditions.

Each kind of entity except the volume has one geometric property:

| Entity | Field | Type | Description |
|--------|-------|------|-------------|
| Point | volume | Number | Volume of the point in `m^3` |
| Line | crossArea | Number | Cross-sectional area of the line in `m^2` |
| Surface | thickness | Number | Thickness of the surface in `m` |

### 5.3 Entity Group Index

Fields named `elementGroupIDs` reference entities by a common index. It counts all points first, followed by lines, surfaces and volumes. In a model with 1 point, 0 lines and 3 surfaces, the first surface has index 1 and the first volume has index 4.

### 5.4 Display Data Object

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| visible | Boolean | false | Entity is shown |
| selected | Boolean | false | Entity is selected |
| color | Array\<Integer\> | random | Red, green, blue and alpha (0-255), exactly 4 numbers |
| drawWire | Boolean | false | Draw as wireframe |
| drawEdges | Boolean | false | Draw element edges |
| drawNodes | Boolean | false | Draw element nodes |
| drawElementNumbers | Boolean | false | Draw element numbers |
| drawNodeNumbers | Boolean | false | Draw node numbers |
| drawArrowHeads | Boolean | false | Draw arrow heads |
| drawEqualArrowLength | Boolean | false | Draw arrows with equal length |
| drawArrowFrom | Boolean | true | Arrows point away from the node, otherwise they point at it |
| drawBoundaryConditions | Boolean | false | Draw boundary condition symbols |
| colorByPatch | Boolean | false | Color by element patch |
| colorByViewFactor | Boolean | false | Color by view factor |
| variables | Array | empty | Results shown on the entity, objects with fields `type` (String, see [Variables](#11-variables)) and `displayType` (Integer) |

The `displayType` is a sum of 1 (color by the value) and 2 (deform by the displacement), 0 shows nothing.

_Note: Entities are not visible unless `visible` is set to true._

## 6. Conditions

### 6.1 Common Fields

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| type | String | Yes | Condition type, see the tables below |
| name | String | Yes | Condition name |
| components | Array | Yes | Array of Component objects, in the order given in the tables below |
| problemTypeMask | Integer | Yes | Sum of codes of problem types the condition applies to, see [Problem Types](#10-problem-types) |
| applyOnPoint | Boolean | Boundary only | Condition can be applied on points |
| applyOnLine | Boolean | Boundary only | Condition can be applied on lines |
| applyOnSurface | Boolean | Boundary only | Condition can be applied on surfaces |
| applyOnVolume | Boolean | Boundary only | Condition can be applied on volumes |

_Note: These fields are not filled in from the condition type. All of them must be written with the values given in the tables below._

### 6.2 Component Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| type | String | Yes | Variable which is prescribed, see [Variables](#11-variables) |
| keyType | String | No | Quantity the values depend on, `var-time` |
| table | Array | Yes | Array of objects with fields `key` (time in `s`) and `value` (in units of the variable), at least one |
| enabled | Boolean | No | Component is used, true if left out. Applies to conditions with optional components |
| name | String | No | Component name, taken from the variable if left out |
| units | String | No | Component units, taken from the variable if left out. Values are not converted |

The table is evaluated the same way as in the material file: a single entry is a constant value, values between two times are linearly interpolated and values outside of the table are those of the nearest entry.

### 6.3 Boundary Condition Object

In addition to the common fields, a boundary condition has:

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| explicit | Boolean | Yes | Condition prescribes the value of the solved variable |
| optional | Boolean | Yes | Components can be disabled one by one. True only for `bc-displacement` |
| hasLocalDirection | Boolean | Yes | Condition acts in a local direction. True only for `bc-normal_displacement` and `bc-roller_displacement` |
| explicitLocalDirection | Boolean | No | Use `direction` instead of the direction given by the geometry, false if left out. Points always use `direction` |
| direction | Vector | No | Local direction, `[0, 0, 1]` if left out |

The column **On** lists entities the condition can be applied on: point (P), line (L), surface (S) and volume (V).

| Type | Name | On | explicit | problemTypeMask | Components |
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

### 6.4 Initial Condition Object

An initial condition has only the common fields.

| Type | Name | problemTypeMask | Components |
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

### 6.5 Environment Condition Object

An environment condition has only the common fields.

| Type | Name | problemTypeMask | Components |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Post-Processing Entities

All of them have the [common fields](#51-common-fields) of an entity. The field `variableType` is an identifier from [Variables](#11-variables), the field `elementGroupIDs` lists the entities the result is drawn on, see [Entity Group Index](#53-entity-group-index).

| Object | Field | Type | Required | Description |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | String | Yes | Displayed variable |
| Vector Field | elementGroupIDs | Array\<Integer\> | Yes | Entities the field is drawn on |
| Vector Field | type3d | Boolean | No | Draw three-dimensional arrows, true if left out |
| Scalar Field | variableType | String | Yes | Displayed variable |
| Scalar Field | elementGroupIDs | Array\<Integer\> | Yes | Entities the field is drawn on |
| Scalar Field | type3d | Boolean | No | Draw three-dimensional symbols, true if left out |
| Scalar Field | minPointSize | Number | No | Smallest point size, 0 if left out |
| Scalar Field | maxPointSize | Number | No | Largest point size, 10 if left out |
| Stream Line | variableType | String | Yes | Vector variable the line follows |
| Stream Line | position | Vector | Yes | Start position in `m` |
| Stream Line | lineWidth | Integer | No | Line thickness in pixels (1-16), 1 if left out |
| Cut | plane | Object | Yes | Cutting plane with fields `position` (Vector) and `normal` (Vector) |
| Cut | elementGroupIDs | Array\<Integer\> | Yes | Entities which are cut |
| Iso | variableType | String | Yes | Variable the surface is constructed from |
| Iso | variableValue | Number | Yes | Value of the variable on the surface |
| Iso | elementGroupIDs | Array\<Integer\> | Yes | Entities the surface is constructed in |

## 8. Problem

### 8.1 Problem Object

| Field | Type | Description |
|-------|------|-------------|
| taskTree | Task Object | Problem types to solve and their order |
| timeSolver | Time Solver Object | Time dependent solution |
| matrixSolvers | Array | Array of Matrix Solver objects |
| monitoringPoints | Object | Object with a single field `points`, array of Monitoring Point objects |
| setup | Setup Object | Settings of individual problem types |

### 8.2 Task Object

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| problemType | String | "" | Problem type, see [Problem Types](#10-problem-types). An empty string is a group of tasks |
| children | Array | empty | Array of Task objects solved one after another, used only by a group |
| nIterations | Integer | 1 | Number of repetitions of the group |
| cvgValue | Number | 1e-5 | Convergence value which ends the repetitions early, 0 runs all of them |

The top task is a group, problem types are its children:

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

### 8.3 Time Solver Object

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| enabled | Boolean | false | Solve a time dependent problem |
| timeMarchApproximation | Integer | 0 | 0 - central difference, 1 - backward difference, 2 - forward difference |
| inputStartTime | Number | 0 | Start time in `s` |
| inputTimeStepSize | Number | 0.001 | Time step size in `s` |
| inputNTimeSteps | Integer | 1 | Number of time steps |
| outputFrequency | Integer | 1 | Results are saved each n-th time step |
| times | Array\<Number\> | one step | Times of all time steps in `s` |
| currentTimeStep | Integer | 0 | Index of the current time step in `times` |
| computedTime | Number | 0 | Last computed time in `s` |

### 8.4 Matrix Solver Object

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| type | Integer | | 1 - conjugate gradient (CG), 2 - generalized minimal residual (GMRES) |
| nInnerIterations | Integer | 10 (CG), 200 (GMRES) | Number of inner iterations |
| nOuterIterations | Integer | 1000 (CG), 10 (GMRES) | Number of outer iterations |
| solverCvgValue | Number | 1e-10 | Convergence value |
| outputFrequency | Integer | 100 | Convergence is written each n-th iteration |

An object without a valid `type` is ignored. A solver which is not listed keeps its default configuration.

### 8.5 Monitoring Point Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| variableType | String | Yes | Monitored variable, see [Variables](#11-variables) |
| position | Vector | Yes | Position in `m` |

### 8.6 Setup Object

| Object | Field | Type | Default | Description |
|--------|-------|------|---------|-------------|
| | restart | Boolean | false | Continue from the stored results |
| radiationSetup | resolution | Integer | 200 | View factor resolution: 100 - low, 200 - medium, 300 - high |
| radiationSetup | viewFactorMatrixFile | String | "" | View factor matrix file |
| modalSetup | method | Integer | 1 | 0 - dominant mode, 1 - multiple modes |
| modalSetup | nIterations | Integer | 100 | Number of iterations |
| modalSetup | nModesToExtract | Integer | 10 | Number of modes to extract |
| modalSetup | convergenceValue | Number | 1e-9 | Convergence value |
| modalSetup | mode | Integer | 0 | Index of the current mode |
| modalSetup | frequency | Number | 0 | Frequency of the current mode in `Hz` |
| meshSetup | variables | Array\<String\> | empty | Variables the mesh is refined for |
| meshSetup | minEdgeLength | Number | 0 | Minimum edge length in `m` |
| meshSetup | maxEdgeLength | Number | 0 | Maximum edge length in `m` |
| acousticSetup | analysisType | Integer | 0 | 0 - transient, 1 - harmonic |
| acousticSetup | frequencyStart | Number | 20 | First frequency in `Hz` |
| acousticSetup | frequencyStep | Number | 20 | Frequency increment in `Hz` |
| acousticSetup | nFrequencies | Integer | 1 | Number of frequencies |
| acousticSetup | referencePressure | Number | 2e-5 | Reference pressure of the sound pressure level in `Pa` |
| acousticSetup | frequencyIndex | Integer | 0 | Index of the current frequency |
| particleSetup | maximumSaturation | Number | 0 | Highest possible concentration in `kg/m^3`, 0 means unlimited |
| particleSetup | diffusionCoefficient | Number | 0 | Diffusion coefficient in `m^2/s` |
| stressSetup | transientType | Integer | 0 | 0 - dynamic, 1 - quasi-static |
| stressSetup | hhtAlpha | Number | 0 | Hilber-Hughes-Taylor coefficient from -1/3 to 0 |
| stressSetup | lumpedMass | Boolean | false | Use lumped mass matrix |
| fluidSetup | turbulenceModel | Integer | 0 | 0 - none (laminar), 1 - zero-equation, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Number | 0.05 | Turbulence intensity at inflow from 0 to 1, used by k-epsilon |
| fluidSetup | interfaceTracking | Boolean | false | Track interface of two fluids |

## 9. Results

A model which has not been solved does not need this object.

### 9.1 Results Object

| Field | Type | Description |
|-------|------|-------------|
| nNodes | Integer | Number of nodes the results belong to |
| nElements | Integer | Number of elements the results belong to |
| variables | Array | Array of Variable objects |
| supportReactions | Array | Array of Support Reaction objects |
| appliedLoad | Vector | Total applied load in `N` |

The sizes `nNodes` and `nElements` are taken from the mesh when the file is opened. A variable whose number of values does not match the mesh is removed.

### 9.2 Variable Object

| Field | Type | Required | Description |
|-------|------|----------|-------------|
| type | String | Yes | Variable type, see [Variables](#11-variables) |
| applyType | Integer | Yes | What the values belong to: 1 - nodes, 2 - elements |
| name | String | Yes | Variable name |
| units | String | Yes | Variable units |
| vectors | Array | Yes | One object for a scalar, three (x, y, z) for a vector |
| data | Object | No | Display settings of the variable |

Each object in `vectors` has the fields `name` (String), `units` (String) and `values` (Array\<Number\>) with one value for each node or element.

The object `data` has the fields:

| Field | Type | Description |
|-------|------|-------------|
| minDisplayValue | Number | Lowest displayed value |
| maxDisplayValue | Number | Highest displayed value |
| displayValueRange | Boolean | Show the value range |
| valueRangeName | String | Name of the value range |
| scale | Number | Scale of vectors or deformation |

### 9.3 Support Reaction Object

| Field | Type | Description |
|-------|------|-------------|
| entityType | Integer | Kind of the supporting entity: 1 - point, 2 - line, 4 - surface, 8 - volume |
| name | String | Name of the supporting entity |
| force | Vector | Reaction force in `N` |

## 10. Problem Types

| Type | Name | Code |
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

_Note: The general wave problem (`prb-wave`) is reserved and is not offered by the application._

The code is used in `problemTypeMask`. For example 96 (32 + 64) stands for both heat transfer in fluids and heat transfer.

## 11. Variables

| Type | Name | Units |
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

_Note: The identifiers `var-acoustic_particle_velocitty` and `var-heat_transfer_coefficientt` are part of the file format including their spelling._

## 12. Example

Below is an example of a steel tetrahedron with a prescribed temperature on one of its faces, prepared for a heat transfer calculation:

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

## 13. Implementation Notes

**Consistency:** A file is refused if an element has an unknown type or a wrong number of nodes, or if `nodeIDs` or `elementIDs` contain an index which does not exist. Invalid indices in `elementGroupIDs` are removed. Entities may contain only elements of their own kind.

**Compression:** A file with the extension `.json.gz` is the same JSON compressed by gzip, usually to about a quarter of the size. It can be uncompressed by common tools. The application writes it when *JSON file layout* in *Application settings* is set to *Compressed*, or when "Compressed JSON model files" is selected in the save dialog.

**Records:** Each time step, mode or frequency of a time dependent, modal or harmonic solution is stored in its own file, e.g. `model-00000012.json`. The model file `model.json` is a whole model with the results of the last stored one. A model without such solution is a single file.

**Unknown Types:** Apart from element types, an unknown type identifier is not reported as an error. It is replaced by the type "none", e.g. `var-none`.

**Unknown Content:** Unknown keys are ignored and are lost when the model is saved.

**Key Order:** The order of keys is not significant. The library writes all keys, in alphabetical order.
