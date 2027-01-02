# Специфікація JSON-файлу моделі

## 1. Огляд

Цей документ описує формат JSON моделі. Один об’єкт JSON містить одну модель: її сітку, сутності з матеріалами та умовами, налаштування розв’язуваної задачі та обчислені результати.

Файли мають розширення `.json` і кодування UTF-8.

_Примітка: Програма зберігає нові моделі в цьому форматі. Моделі можна також зберігати у файлах `.rbm` (двійковий) і `.ram` (текстовий), які менші та швидше завантажуються: у діалозі збереження виберіть "Файли моделі Range" і вкажіть назву файлу з розширенням `.rbm` або `.ram`. Модель, відкрита з такого файлу, зберігається в початковому форматі._

## 2. Структура верхнього рівня

JSON-файл містить один об’єкт Model з такими ключами:

| Ключ | Тип | Опис |
|-----|------|-------------|
| name | Рядок | Назва моделі |
| description | Рядок | Опис моделі |
| nodes | Масив | Масив об’єктів Node, див. [Сітка](#4-сітка) |
| elements | Масив | Масив об’єктів Element |
| points | Масив | Масив об’єктів Point, див. [Сутності](#5-сутності) |
| lines | Масив | Масив об’єктів Line |
| surfaces | Масив | Масив об’єктів Surface |
| volumes | Масив | Масив об’єктів Volume |
| vectorFields | Масив | Масив об’єктів Vector Field, див. [Сутності для показу результатів](#7-сутності-для-показу-результатів) |
| scalarFields | Масив | Масив об’єктів Scalar Field |
| streamLines | Масив | Масив об’єктів Stream Line |
| cuts | Масив | Масив об’єктів Cut |
| isos | Масив | Масив об’єктів Iso |
| data | Об’єкт | Дані відображення моделі з єдиним логічним полем `selected` |
| problem | Об’єкт Problem | Налаштування задачі, див. [Задача](#8-задача) |
| results | Об’єкт Results | Обчислені результати, див. [Результати](#9-результати) |
| surfaceNeighbors | Масив | Сусіди поверхневих елементів, див. [Сусіди елементів](#43-сусіди-елементів) |
| volumeNeighbors | Масив | Сусіди об’ємних елементів |

Файл не містить версії формату.

## 3. Домовленості

**Необов’язкові ключі:** Ключ, який не вказано або який має значення іншого типу, зберігає типове значення. Завжди мають бути вказані лише `nodes` і `elements`. Поля, позначені в таблицях нижче як обов’язкові, — це ті, без яких об’єкт не можна використати.

**Індекси:** Вузли, елементи та сутності не мають власного ідентифікатора. На них посилаються за їхнім номером у масиві, починаючи з 0.

**Вектор:** Масив рівно з 3 чисел `[x, y, z]`.

**Числа, які не є скінченними:** JSON не може їх подати, вони зберігаються як рядки "nan", "inf" і "-inf".

**Цілі числа:** Кількості та індекси мають бути цілими невід’ємними числами. Якщо хоча б один елемент масиву індексів недійсний, ігнорується весь масив.

**Одиниці:** Усі значення наведено в одиницях SI, координати — в `m`.

**Числові коди:** Деякі параметри зберігаються як числа, а не як назви. Невідомий код ігнорується, і використовується типове значення.

## 4. Сітка

### 4.1 Об’єкт Node

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| x | Число | Так | Координата X в `m` |
| y | Число | Так | Координата Y в `m` |
| z | Число | Так | Координата Z в `m` |

### 4.2 Об’єкт Element

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| type | Рядок | Так | Тип елемента, див. таблицю нижче |
| nodeIDs | Масив\<Ціле число\> | Так | Індекси вузлів елемента, їхня кількість має відповідати типу елемента |

| Тип | Сутність | Вузли | Опис |
|------|--------|-------|-------------|
| `elem-point` | Точка | 1 | Точка |
| `elem-truss1` | Лінія | 2 | Лінійна лінія |
| `elem-truss2` | Лінія | 3 | Квадратична лінія: два кінці та середина |
| `elem-triangle1` | Поверхня | 3 | Лінійний трикутник |
| `elem-triangle2` | Поверхня | 6 | Квадратичний трикутник: три вершини та середини ребер 0-1, 1-2, 2-0 |
| `elem-1uadrilateral1` | Поверхня | 4 | Лінійний чотирикутник |
| `elem-tetrahedron1` | Об’єм | 4 | Лінійний тетраедр |
| `elem-tetrahedron2` | Об’єм | 10 | Квадратичний тетраедр: чотири вершини та середини ребер 0-1, 1-2, 2-0, 0-3, 1-3, 2-3 |

Ідентифікатори `elem-beam1`, `elem-beam2`, `elem-quadrilateral2`, `elem-wedge1` і `elem-hexahedron1` зарезервовано для елементів, які не реалізовано.

_Примітка: Ідентифікатор лінійного чотирикутника пишеться `elem-1uadrilateral1`. Таке написання є частиною формату файлу, `elem-quadrilateral1` не розпізнається._

### 4.3 Сусіди елементів

`surfaceNeighbors` і `volumeNeighbors` містять для кожного елемента моделі один масив індексів елементів у порядку `elements`. Елементи інших видів мають порожній масив. Два елементи є сусідами, якщо мають спільне ребро (поверхневі елементи) або грань (об’ємні елементи).

```json
"surfaceNeighbors": [ [1], [0], [] ]
```

Обидва ключі можна не вказувати, тоді сусіди обчислюються під час відкриття файлу. Те саме відбувається, якщо списки не відповідають елементам.

## 5. Сутності

### 5.1 Спільні поля

Усі сутності, зокрема й для показу результатів, мають такі поля:

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| name | Рядок | Ні | Назва сутності |
| data | Об’єкт Display Data | Ні | Властивості відображення |

### 5.2 Об’єкти Point, Line, Surface і Volume

Ці сутності складаються з елементів. Крім спільних полів, вони мають:

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| elementIDs | Масив\<Ціле число\> | Так | Індекси елементів, що утворюють сутність |
| material | Об’єкт Material | Ні | Матеріал, див. [Специфікація JSON-файлу матеріалу](general_Material_JSON_specification.md) |
| boundaryConditions | Масив | Ні | Масив об’єктів Boundary Condition |
| initialConditions | Масив | Ні | Масив об’єктів Initial Condition |
| environmentConditions | Масив | Ні | Масив об’єктів Environment Condition |

Сутність має щонайбільше одну умову кожного типу. Якщо тип повторюється, використовується остання.

Якщо `environmentConditions` не вказано, сутність отримує типові прискорення вільного падіння та температуру. Порожній масив означає відсутність умов навколишнього середовища.

Кожен вид сутності, крім об’єму, має одну геометричну властивість:

| Сутність | Поле | Тип | Опис |
|--------|-------|------|-------------|
| Точка | volume | Число | Об’єм точки в `m^3` |
| Лінія | crossArea | Число | Площа поперечного перерізу лінії в `m^2` |
| Поверхня | thickness | Число | Товщина поверхні в `m` |

### 5.3 Індекс групи сутностей

Поля з назвою `elementGroupIDs` посилаються на сутності за спільним індексом. Спочатку нумеруються всі точки, потім лінії, поверхні та об’єми. У моделі з 1 точкою, 0 ліній і 3 поверхнями перша поверхня має індекс 1, а перший об’єм — індекс 4.

### 5.4 Об’єкт Display Data

| Поле | Тип | Типово | Опис |
|-------|------|---------|-------------|
| visible | Логічне значення | false | Сутність показується |
| selected | Логічне значення | false | Сутність вибрано |
| color | Масив\<Ціле число\> | випадковий | Червоний, зелений, синій та альфа (0-255), рівно 4 числа |
| drawWire | Логічне значення | false | Малювати як каркас |
| drawEdges | Логічне значення | false | Малювати ребра елементів |
| drawNodes | Логічне значення | false | Малювати вузли елементів |
| drawElementNumbers | Логічне значення | false | Малювати номери елементів |
| drawNodeNumbers | Логічне значення | false | Малювати номери вузлів |
| drawArrowHeads | Логічне значення | false | Малювати вістря стрілок |
| drawEqualArrowLength | Логічне значення | false | Малювати стрілки однакової довжини |
| drawArrowFrom | Логічне значення | true | Стрілки спрямовані від вузла, інакше — до нього |
| drawBoundaryConditions | Логічне значення | false | Малювати символи граничних умов |
| colorByPatch | Логічне значення | false | Колір за ділянкою елементів |
| colorByViewFactor | Логічне значення | false | Колір за кутовим коефіцієнтом |
| variables | Масив | порожній | Результати, показані на сутності, об’єкти з полями `type` (Рядок, див. [Змінні](#11-змінні)) і `displayType` (Ціле число) |

Значення `displayType` є сумою 1 (колір за значенням) і 2 (деформація за переміщенням), 0 не показує нічого.

_Примітка: Сутності невидимі, якщо для `visible` не встановлено true._

## 6. Умови

### 6.1 Спільні поля

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| type | Рядок | Так | Тип умови, див. таблиці нижче |
| name | Рядок | Так | Назва умови |
| components | Масив | Так | Масив об’єктів Component у порядку, наведеному в таблицях нижче |
| problemTypeMask | Ціле число | Так | Сума кодів типів задач, для яких діє умова, див. [Типи задач](#10-типи-задач) |
| applyOnPoint | Логічне значення | Лише граничні | Умову можна застосувати до точок |
| applyOnLine | Логічне значення | Лише граничні | Умову можна застосувати до ліній |
| applyOnSurface | Логічне значення | Лише граничні | Умову можна застосувати до поверхонь |
| applyOnVolume | Логічне значення | Лише граничні | Умову можна застосувати до об’ємів |

_Примітка: Ці поля не заповнюються за типом умови. Усі вони мають бути записані зі значеннями, наведеними в таблицях нижче._

### 6.2 Об’єкт Component

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| type | Рядок | Так | Змінна, що задається, див. [Змінні](#11-змінні) |
| keyType | Рядок | Ні | Величина, від якої залежать значення, `var-time` |
| table | Масив | Так | Масив об’єктів з полями `key` (час у `s`) і `value` (в одиницях змінної), щонайменше один |
| enabled | Логічне значення | Ні | Складова використовується, true, якщо не вказано. Стосується умов з необов’язковими складовими |
| name | Рядок | Ні | Назва складової, якщо її не вказано, береться зі змінної |
| units | Рядок | Ні | Одиниці складової, якщо їх не вказано, беруться зі змінної. Значення не перераховуються |

Таблиця обчислюється так само, як у файлі матеріалу: єдиний запис є сталим значенням, значення між двома моментами часу лінійно інтерполюються, а поза таблицею використовується значення найближчого запису.

### 6.3 Об’єкт Boundary Condition

Крім спільних полів, гранична умова має:

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| explicit | Логічне значення | Так | Умова задає значення розв’язуваної змінної |
| optional | Логічне значення | Так | Складові можна вимикати окремо. True лише для `bc-displacement` |
| hasLocalDirection | Логічне значення | Так | Умова діє в локальному напрямку. True лише для `bc-normal_displacement` і `bc-roller_displacement` |
| explicitLocalDirection | Логічне значення | Ні | Використовувати `direction` замість напрямку, заданого геометрією, false, якщо не вказано. Точки завжди використовують `direction` |
| direction | Вектор | Ні | Локальний напрямок, `[0, 0, 1]`, якщо не вказано |

Стовпець **На** наводить сутності, до яких можна застосувати умову: точка (P), лінія (L), поверхня (S) та об’єм (V).

| Тип | Назва | На | explicit | problemTypeMask | Складові |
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

### 6.4 Об’єкт Initial Condition

Початкова умова має лише спільні поля.

| Тип | Назва | problemTypeMask | Складові |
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

### 6.5 Об’єкт Environment Condition

Умова навколишнього середовища має лише спільні поля.

| Тип | Назва | problemTypeMask | Складові |
|------|------|-----------------|------------|
| `ec-gravitational_acceleration` | Gravitational acceleration | 1808 | `var-g_acceleration_x`, `var-g_acceleration_y`, `var-g_acceleration_z` |
| `ec-temperature` | Temperature | 4087 | `var-temperature` |

## 7. Сутності для показу результатів

Усі вони мають [спільні поля](#51-спільні-поля) сутності. Поле `variableType` є ідентифікатором зі списку [Змінні](#11-змінні), поле `elementGroupIDs` наводить сутності, на яких малюється результат, див. [Індекс групи сутностей](#53-індекс-групи-сутностей).

| Об’єкт | Поле | Тип | Обов’язкове | Опис |
|--------|-------|------|----------|-------------|
| Vector Field | variableType | Рядок | Так | Показана змінна |
| Vector Field | elementGroupIDs | Масив\<Ціле число\> | Так | Сутності, на яких малюється поле |
| Vector Field | type3d | Логічне значення | Ні | Малювати тривимірні стрілки, true, якщо не вказано |
| Scalar Field | variableType | Рядок | Так | Показана змінна |
| Scalar Field | elementGroupIDs | Масив\<Ціле число\> | Так | Сутності, на яких малюється поле |
| Scalar Field | type3d | Логічне значення | Ні | Малювати тривимірні символи, true, якщо не вказано |
| Scalar Field | minPointSize | Число | Ні | Найменший розмір точки, 0, якщо не вказано |
| Scalar Field | maxPointSize | Число | Ні | Найбільший розмір точки, 10, якщо не вказано |
| Stream Line | variableType | Рядок | Так | Векторна змінна, уздовж якої проходить лінія |
| Stream Line | position | Вектор | Так | Початкове положення в `m` |
| Stream Line | lineWidth | Ціле число | Ні | Товщина лінії в пікселях (1-16), 1, якщо не вказано |
| Cut | plane | Об’єкт | Так | Площина перерізу з полями `position` (Вектор) і `normal` (Вектор) |
| Cut | elementGroupIDs | Масив\<Ціле число\> | Так | Сутності, які перерізаються |
| Iso | variableType | Рядок | Так | Змінна, за якою будується поверхня |
| Iso | variableValue | Число | Так | Значення змінної на поверхні |
| Iso | elementGroupIDs | Масив\<Ціле число\> | Так | Сутності, у яких будується поверхня |

## 8. Задача

### 8.1 Об’єкт Problem

| Поле | Тип | Опис |
|-------|------|-------------|
| taskTree | Об’єкт Task | Розв’язувані типи задач та їхній порядок |
| timeSolver | Об’єкт Time Solver | Розв’язок, залежний від часу |
| matrixSolvers | Масив | Масив об’єктів Matrix Solver |
| monitoringPoints | Об’єкт | Об’єкт з єдиним полем `points`, масивом об’єктів Monitoring Point |
| setup | Об’єкт Setup | Налаштування окремих типів задач |

### 8.2 Об’єкт Task

| Поле | Тип | Типово | Опис |
|-------|------|---------|-------------|
| problemType | Рядок | "" | Тип задачі, див. [Типи задач](#10-типи-задач). Порожній рядок означає групу завдань |
| children | Масив | порожній | Масив об’єктів Task, що розв’язуються один за одним, використовується лише групою |
| nIterations | Ціле число | 1 | Кількість повторень групи |
| cvgValue | Число | 1e-5 | Значення збіжності, яке достроково завершує повторення, за 0 виконуються всі повторення |

Завдання верхнього рівня є групою, типи задач є його дочірніми елементами:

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

### 8.3 Об’єкт Time Solver

| Поле | Тип | Типово | Опис |
|-------|------|---------|-------------|
| enabled | Логічне значення | false | Розв’язувати задачу, залежну від часу |
| timeMarchApproximation | Ціле число | 0 | 0 - центральна різниця, 1 - різниця назад, 2 - різниця вперед |
| inputStartTime | Число | 0 | Початковий час у `s` |
| inputTimeStepSize | Число | 0.001 | Розмір кроку часу в `s` |
| inputNTimeSteps | Ціле число | 1 | Кількість кроків часу |
| outputFrequency | Ціле число | 1 | Результати зберігаються кожен n-й крок часу |
| times | Масив\<Число\> | один крок | Моменти всіх кроків часу в `s` |
| currentTimeStep | Ціле число | 0 | Індекс поточного кроку часу в `times` |
| computedTime | Число | 0 | Останній обчислений момент часу в `s` |

### 8.4 Об’єкт Matrix Solver

| Поле | Тип | Типово | Опис |
|-------|------|---------|-------------|
| type | Ціле число |  | 1 - метод спряжених градієнтів (CG), 2 - узагальнений метод мінімальних нев’язок (GMRES) |
| nInnerIterations | Ціле число | 10 (CG), 200 (GMRES) | Кількість внутрішніх ітерацій |
| nOuterIterations | Ціле число | 1000 (CG), 10 (GMRES) | Кількість зовнішніх ітерацій |
| solverCvgValue | Число | 1e-10 | Порогове значення збіжності |
| outputFrequency | Ціле число | 100 | Збіжність записується кожну n-ту ітерацію |

Об’єкт без дійсного `type` ігнорується. Розв’язувач, якого не вказано, зберігає типові налаштування.

### 8.5 Об’єкт Monitoring Point

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| variableType | Рядок | Так | Відстежувана змінна, див. [Змінні](#11-змінні) |
| position | Вектор | Так | Положення в `m` |

### 8.6 Об’єкт Setup

| Об’єкт | Поле | Тип | Типово | Опис |
|--------|-------|------|---------|-------------|
|  | restart | Логічне значення | false | Продовжити зі збережених результатів |
| radiationSetup | resolution | Ціле число | 200 | Роздільність кутових коефіцієнтів: 100 - низька, 200 - середня, 300 - висока |
| radiationSetup | viewFactorMatrixFile | Рядок | "" | Файл матриці кутових коефіцієнтів |
| modalSetup | method | Ціле число | 1 | 0 - домінантна форма, 1 - кілька форм |
| modalSetup | nIterations | Ціле число | 100 | Кількість ітерацій |
| modalSetup | nModesToExtract | Ціле число | 10 | Кількість шуканих форм коливань |
| modalSetup | convergenceValue | Число | 1e-9 | Порогове значення збіжності |
| modalSetup | mode | Ціле число | 0 | Індекс поточної форми |
| modalSetup | frequency | Число | 0 | Частота поточної форми в `Hz` |
| meshSetup | variables | Масив\<Рядок\> | порожній | Змінні, за якими подрібнюється сітка |
| meshSetup | minEdgeLength | Число | 0 | Найменша довжина ребра в `m` |
| meshSetup | maxEdgeLength | Число | 0 | Найбільша довжина ребра в `m` |
| acousticSetup | analysisType | Ціле число | 0 | 0 - перехідний, 1 - гармонічний |
| acousticSetup | frequencyStart | Число | 20 | Перша частота в `Hz` |
| acousticSetup | frequencyStep | Число | 20 | Приріст частоти в `Hz` |
| acousticSetup | nFrequencies | Ціле число | 1 | Кількість частот |
| acousticSetup | referencePressure | Число | 2e-5 | Опорний тиск рівня звукового тиску в `Pa` |
| acousticSetup | frequencyIndex | Ціле число | 0 | Індекс поточної частоти |
| particleSetup | maximumSaturation | Число | 0 | Найбільша можлива концентрація в `kg/m^3`, 0 означає без обмеження |
| particleSetup | diffusionCoefficient | Число | 0 | Коефіцієнт дифузії в `m^2/s` |
| stressSetup | transientType | Ціле число | 0 | 0 - динамічний, 1 - квазістатичний |
| stressSetup | hhtAlpha | Число | 0 | Коефіцієнт Гілбера-Г’юза-Тейлора від -1/3 до 0 |
| stressSetup | lumpedMass | Логічне значення | false | Використовувати матрицю зосередженої маси |
| fluidSetup | turbulenceModel | Ціле число | 0 | 0 - немає (ламінарний), 1 - без рівнянь, 2 - k-epsilon |
| fluidSetup | turbulenceIntensity | Число | 0.05 | Інтенсивність турбулентності на вході від 0 до 1, використовується k-epsilon |
| fluidSetup | interfaceTracking | Логічне значення | false | Відстежувати межу двох рідин |

## 9. Результати

Моделі, яку не розв’язано, цей об’єкт не потрібен.

### 9.1 Об’єкт Results

| Поле | Тип | Опис |
|-------|------|-------------|
| nNodes | Ціле число | Кількість вузлів, до яких належать результати |
| nElements | Ціле число | Кількість елементів, до яких належать результати |
| variables | Масив | Масив об’єктів Variable |
| supportReactions | Масив | Масив об’єктів Support Reaction |
| appliedLoad | Вектор | Сумарне прикладене навантаження в `N` |

Розміри `nNodes` і `nElements` під час відкриття файлу беруться з сітки. Змінна, кількість значень якої не відповідає сітці, вилучається.

### 9.2 Об’єкт Variable

| Поле | Тип | Обов’язкове | Опис |
|-------|------|----------|-------------|
| type | Рядок | Так | Тип змінної, див. [Змінні](#11-змінні) |
| applyType | Ціле число | Так | До чого належать значення: 1 - вузли, 2 - елементи |
| name | Рядок | Так | Назва змінної |
| units | Рядок | Так | Одиниці змінної |
| vectors | Масив | Так | Один об’єкт для скаляра, три (x, y, z) для вектора |
| data | Об’єкт | Ні | Налаштування відображення змінної |

Кожен об’єкт у `vectors` має поля `name` (Рядок), `units` (Рядок) і `values` (Масив\<Число\>) з одним значенням для кожного вузла або елемента.

Об’єкт `data` має поля:

| Поле | Тип | Опис |
|-------|------|-------------|
| minDisplayValue | Число | Найменше показане значення |
| maxDisplayValue | Число | Найбільше показане значення |
| displayValueRange | Логічне значення | Показувати діапазон значень |
| valueRangeName | Рядок | Назва діапазону значень |
| scale | Число | Масштаб векторів або деформації |

### 9.3 Об’єкт Support Reaction

| Поле | Тип | Опис |
|-------|------|-------------|
| entityType | Ціле число | Вид опорної сутності: 1 - точка, 2 - лінія, 4 - поверхня, 8 - об’єм |
| name | Рядок | Назва опорної сутності |
| force | Вектор | Сила реакції в `N` |

## 10. Типи задач

| Тип | Назва | Код |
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

_Примітка: Загальну хвильову задачу (`prb-wave`) зарезервовано, програма її не пропонує._

Код використовується в `problemTypeMask`. Наприклад, 96 (32 + 64) означає і теплообмін у рідинах, і теплообмін.

## 11. Змінні

| Тип | Назва | Одиниці |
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

_Примітка: Ідентифікатори `var-acoustic_particle_velocitty` і `var-heat_transfer_coefficientt` є частиною формату файлу разом із їхнім написанням._

## 12. Приклад

Нижче наведено приклад сталевого тетраедра із заданою температурою на одній із граней, підготовленого до розрахунку теплообміну:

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

## 13. Примітки щодо реалізації

**Узгодженість:** Файл відхиляється, якщо елемент має невідомий тип або неправильну кількість вузлів або якщо `nodeIDs` чи `elementIDs` містять індекс, якого не існує. Недійсні індекси в `elementGroupIDs` вилучаються. Сутності можуть містити лише елементи свого виду.

**Стиснення:** Файл із розширенням `.json.gz` — це той самий JSON, стиснений за допомогою gzip, зазвичай приблизно до чверті розміру. Його можна розпакувати звичайними програмами. Програма записує його, якщо для параметра *Компонування файлу JSON* у *Налаштуваннях програми* вибрано *Стиснене* або якщо у вікні збереження вибрано "Стиснені файли моделі JSON".

**Записи:** Кожен часовий крок, мода або частота залежного від часу, модального або гармонічного розв’язку зберігається у власному файлі, наприклад `model-00000012.json`. Файл моделі `model.json` — це вся модель із результатами останнього збереженого запису. Модель без такого розв’язку — це один файл.

**Невідомі типи:** Окрім типів елементів, про невідомий ідентифікатор типу не повідомляється як про помилку. Він замінюється типом "none", наприклад `var-none`.

**Невідомий вміст:** Невідомі ключі ігноруються та втрачаються під час збереження моделі.

**Порядок ключів:** Порядок ключів не має значення. Бібліотека записує всі ключі в алфавітному порядку.
