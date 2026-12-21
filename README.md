# Planificador de mantenimiento de equipos

Versión de portafolio de un proyecto académico en equipo.

Simulador académico en C++20 para organizar el mantenimiento de equipos de cómputo y laboratorio. Modela incidencias, asigna prioridades, aplica estrategias de mantenimiento y genera resultados de una simulación de 30 días.

**Tecnologías:** C++20, CMake, programación orientada a objetos, archivos de texto, QuickSort y búsqueda binaria.

## Funcionalidades

- Carga de equipos e incidencias desde archivos.
- Priorización y planificación de mantenimiento preventivo, correctivo y de emergencia.
- Simulación de 30 días, generación de reportes y registro de eventos.
- Búsqueda de equipos por identificador.

## Ejecución

Requiere un compilador compatible con C++20 y CMake 3.28 o posterior. Desde la raíz del repositorio:

```bash
cmake -S . -B build
cmake --build build
cd build
./Proyecto01
```

En Windows se debe ejecutar el programa desde la carpeta de construcción que contiene el ejecutable, conservando la ruta relativa a `data/`. Los archivos `simulation_log.txt` y `simulation_report.txt` se generan en el directorio de ejecución.

## Equipo

- Isaias Jimenez Herrera
- Isaac Hernandez Vargas
- Daniel Sequeira Vindas

Proyecto académico del curso EIF-204, Universidad Nacional.

---

## Documento técnico

## 1. Introducción

Este proyecto desarrolla un sistema de planificación de mantenimiento para equipos de cómputo y de laboratorio. El sistema carga equipos e incidencias desde archivos de texto, ejecuta una simulación de 30 días, calcula prioridades de atención, aplica diferentes tipos de mantenimiento y genera archivos de reporte y log.

El proyecto aplica conceptos de programación orientada a objetos del curso EIF-204, incluyendo herencia, polimorfismo, clases abstractas, manejo de excepciones, uso de algoritmos y patrón de diseño.

---

## 2. Diseño de clases

### `Equipment`
Es la clase abstracta base del sistema. Representa un equipo genérico y contiene los atributos comunes:

- identificador
- nombre
- condición
- criticidad
- incidencias activas
- tiempo inactivo
- lista de incidencias asociadas

También define operaciones comunes como calcular prioridad, aumentar tiempo inactivo, agregar incidencias y resolver incidencias luego del mantenimiento.

### `ComputerEquipment`
Hereda de `Equipment` y representa equipos de cómputo. Su atributo propio es la versión del sistema operativo.

### `LaboratoryEquipment`
Hereda de `Equipment` y representa equipos de laboratorio. Su atributo propio es la fecha de calibración. Además, incluye una operación adicional para calibración del sensor.

### `Incident`
Representa una incidencia asociada a un equipo. Guarda:

- id
- descripción
- severidad
- día de aparición
- estado activo o resuelto
- referencia al equipo relacionado

### `MaintenanceStrategy`
Es una clase abstracta que representa una estrategia de mantenimiento. Define la operación común `execute(Equipment&)`.

De ella heredan:

- `PreventiveMaintenance`
- `CorrectiveMaintenance`
- `EmergencyMaintenance`

### `MaintenanceScheduler`
Se encarga de decidir qué estrategia de mantenimiento aplicar según la condición del equipo.

### `MaintenancePlannerSystem`
Es la clase coordinadora del sistema. Controla la simulación, activa incidencias, deteriora equipos, ordena por prioridad, selecciona equipos a atender, aplica mantenimiento y genera resultados diarios.

### Clases de apoyo
- `DataLoader`: carga equipos e incidencias desde archivos
- `ReportGenerator`: genera reportes diarios
- `EquipmentSorter`: ordena equipos por prioridad
- `EquipmentSearcher`: busca equipos por identificador
- `ILogger`: interfaz de logging
- `FileLogger`: implementación concreta del logger

---
## 3. Relaciones entre clases

### Herencia

- `ComputerEquipment` **hereda** de `Equipment`.
- `LaboratoryEquipment` **hereda** de `Equipment`.
- `PreventiveMaintenance`, `CorrectiveMaintenance` y `EmergencyMaintenance` **heredan** de `MaintenanceStrategy`.
- `FileLogger` **hereda** de `ILogger`.

La herencia se utilizó para reutilizar comportamiento común y permitir polimorfismo.

### Asociación

- `Incident` tiene una **asociación** con `Equipment`, porque cada incidencia pertenece a un equipo específico.
- `Equipment` también tiene una **asociación** con `Incident`, ya que mantiene una colección de incidencias relacionadas.
- `MaintenancePlannerSystem` se asocia con `ILogger`, `ReportGenerator` y `EquipmentSorter`, porque colabora con esas clases durante la simulación.

Se considera asociación porque los objetos se relacionan entre sí, pero uno no controla por completo la existencia del otro.

### Dependencia

- `DataLoader` tiene una **dependencia** con `Equipment` e `Incident`, porque los crea al cargar los archivos.
- `MaintenanceScheduler` tiene una **dependencia** con `MaintenanceStrategy`, porque selecciona y utiliza una estrategia concreta.
- `EquipmentSearcher` tiene una **dependencia** con `Equipment`, porque trabaja sobre colecciones de equipos.
- `ReportGenerator` depende de `Equipment`, porque usa sus datos para escribir el reporte.

Se considera dependencia porque estas clases usan otras clases para cumplir una tarea, pero no las contienen como parte permanente de su estado principal.

### Agregación

- `MaintenancePlannerSystem` presenta una **agregación** con `Equipment` e `Incident`, porque mantiene colecciones de punteros a estos objetos, pero no es el dueño exclusivo de su ciclo de vida.
- `Equipment` presenta una **agregación** con `Incident`, porque mantiene referencias a incidencias asociadas sin ser necesariamente responsable de crearlas.
- 
Se considera agregación porque existe una relación “tiene-un”, pero las partes pueden existir fuera del objeto contenedor.

### Composición

En este proyecto **no se modeló una composición fuerte** entre las clases principales.

No se consideró composición porque los objetos importantes del sistema, como `Equipment` e `Incident`, pueden existir independientemente de la clase que los usa. Por ejemplo, `MaintenancePlannerSystem` trabaja con equipos e incidencias, pero no define completamente su existencia.

---

## 4. Patrón de diseño implementado

El patrón implementado es **Strategy**.

Se utilizó para representar diferentes tipos de mantenimiento en clases separadas. La clase abstracta `MaintenanceStrategy` define la operación común y las clases concretas implementan cada comportamiento.

Esto permite que el sistema seleccione dinámicamente el tipo de mantenimiento según la condición del equipo, sin tener que concentrar toda la lógica en una sola clase.

La principal ventaja es que el diseño queda más flexible y fácil de extender.

---

## 5. Algoritmos utilizados

### Cálculo de prioridad
La prioridad de cada equipo se calcula con la fórmula:

**prioridad = (criticidad × 0.5) + (incidencias activas × 0.3) + (tiempo inactivo × 0.2)**

Esta fórmula combina los factores más importantes para decidir qué equipo debe atenderse primero.

### QuickSort
Se implementó en `EquipmentSorter` para ordenar los equipos por prioridad de forma descendente. Esto permite seleccionar los equipos más urgentes de cada día.

### Búsqueda binaria
Se implementó en `EquipmentSearcher` para buscar equipos por id. Este algoritmo requiere que la colección esté previamente ordenada por identificador.

---

## 6. Decisiones técnicas relevantes

- Se utilizó una clase abstracta `Equipment` para trabajar con diferentes tipos de equipos mediante polimorfismo.
- Se separaron responsabilidades en varias clases para mejorar el orden del proyecto.
- Se usó `std::unique_ptr` en la carga de datos para manejar mejor la memoria de objetos creados dinámicamente.
- Durante la simulación se utilizan punteros crudos como referencias no dueñas para simplificar el trabajo con colecciones polimórficas.
- Se utilizó `forward declaration` entre `Equipment` e `Incident` para resolver la dependencia mutua.
- En `CorrectiveMaintenance` se utilizó `dynamic_cast` para aplicar una acción exclusiva de `LaboratoryEquipment`, ya que solo ese tipo posee la operación `calibrateSensor()`.

---

## 7. Manejo de errores

El proyecto utiliza excepciones personalizadas para manejar errores de forma más clara:

- `InvalidFile`: cuando un archivo no puede abrirse
- `InvalidFormat`: cuando una línea del archivo no cumple el formato esperado
- `InconsistentOperation`: cuando se detecta una inconsistencia lógica en el sistema

Estas excepciones permiten validar mejor los datos de entrada y evitar que el sistema falle silenciosamente.

---

## 8. Conclusión

El proyecto permitió aplicar varios temas importantes del curso, especialmente herencia, polimorfismo, clases abstractas, manejo de excepciones, algoritmos y patrón Strategy.

El sistema final simula el mantenimiento de equipos durante 30 días, considerando incidencias, deterioro, prioridad, distintos tipos de mantenimiento, reportes y logs. Además, el diseño quedó organizado en clases con responsabilidades separadas, lo cual facilita su comprensión y mantenimiento.
