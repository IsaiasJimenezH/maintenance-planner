#include <iostream>
#include <vector>
#include <algorithm>

#include "domain/equipment/Equipment.h"
#include "domain/equipment/ComputerEquipment.h"
#include "domain/equipment/LaboratoryEquipment.h"
#include "domain/incident/Incident.h"

#include "domain/maintenance/MaintenanceScheduler.h"
#include "services/sorting/EquipmentSorter.h"
#include "services/search/EquipmentSearcher.h"

#include "services/persistence/DataLoader.h"
#include "services/persistence/ReportGenerator.h"
#include "services/logging/FileLogger.h"
#include "../include/app/MaintenancePlannerSystem.h"

int main() {
    // --- Crear equipos ---
    ComputerEquipment pc1("EQ-001", "PC Laboratorio A", 80.0, 7.0, "Ubuntu 22.04");
    LaboratoryEquipment sensor1("EQ-002", "Sensor de temperatura", 65.0, 9.0, "2025-01-15");
    ComputerEquipment pc2("EQ-003", "PC Laboratorio B", 35.0, 6.0, "Windows 10");
    LaboratoryEquipment sensor2("EQ-004", "Sensor de presion", 25.0, 10.0, "2024-11-20");

    // --- Crear incidencias ---
    Incident inc1("INC-001", "Disk failure", Severity::HIGH, 1);
    Incident inc2("INC-002", "Sensor miscalibrated", Severity::CRITICAL, 1);
    Incident inc3("INC-003", "Slow system response", Severity::MEDIUM, 2);
    Incident inc4("INC-004", "Measurement instability", Severity::HIGH, 2);

    // --- Asociar incidencias ---
    pc1.addIncident(&inc1);
    sensor1.addIncident(&inc2);
    pc2.addIncident(&inc3);
    sensor2.addIncident(&inc4);

    // --- Colección polimórfica ---
    std::vector<Equipment*> equipments;
    equipments.push_back(&pc1);
    equipments.push_back(&sensor1);
    equipments.push_back(&pc2);
    equipments.push_back(&sensor2);

    std::cout << "=== INITIAL STATE ===\n";
    for (const auto* equipment : equipments) {
        std::cout << equipment->getId()
                  << " | type=" << equipment->getType()
                  << " | condition=" << equipment->getCondition()
                  << " | priority=" << equipment->calculatePriority()
                  << '\n';
    }

    // --- Simular deterioro de 2 dias ---
    std::cout << "\n=== DETERIORATION FOR 2 DAYS ===\n";
    for (int day = 1; day <= 2; ++day) {
        std::cout << "Day " << day << '\n';
        for (auto* equipment : equipments) {
            equipment->deteriorate();
            equipment->increaseInactiveTime();

            std::cout << "  " << equipment->getId()
                      << " | condition=" << equipment->getCondition()
                      << " | priority=" << equipment->calculatePriority()
                      << " | inactiveTime=" << equipment->getInactiveTime()
                      << '\n';
        }
    }

    // --- Ordenar por prioridad (algoritmo propio) ---
    EquipmentSorter sorter;
    sorter.sortByPriority(equipments);

    std::cout << "\n=== SORTED BY PRIORITY ===\n";
    for (const auto* equipment : equipments) {
        std::cout << equipment->getId()
                  << " | priority=" << equipment->calculatePriority()
                  << " | condition=" << equipment->getCondition()
                  << '\n';
    }

    // --- Aplicar scheduler + strategy a los 2 más prioritarios ---
    MaintenanceScheduler scheduler;

    std::cout << "\n=== APPLYING MAINTENANCE TO TOP 2 ===\n";
    for (int i = 0; i < 2; ++i) {
        Equipment* equipment = equipments[i];

        std::cout << "Before -> "
                  << equipment->getId()
                  << " | condition=" << equipment->getCondition()
                  << " | priority=" << equipment->calculatePriority()
                  << '\n';

        auto strategy = scheduler.chooseStrategy(*equipment);
        std::cout << "  Strategy selected: " << strategy->name() << '\n';

        strategy->execute(*equipment);

        std::cout << "After  -> "
                  << equipment->getId()
                  << " | condition=" << equipment->getCondition()
                  << " | priority=" << equipment->calculatePriority()
                  << '\n';
    }

    // --- Buscar por ID (búsqueda binaria) ---
    std::sort(equipments.begin(), equipments.end(),
              [](Equipment* a, Equipment* b) {
                  return a->getId() < b->getId();
              });

    EquipmentSearcher searcher;
    Equipment* found = searcher.binarySearchById(equipments, "EQ-002");

    std::cout << "\n=== BINARY SEARCH BY ID ===\n";
    if (found != nullptr) {
        std::cout << "Found equipment: "
                  << found->getId()
                  << " | type=" << found->getType()
                  << " | condition=" << found->getCondition()
                  << '\n';
    } else {
        std::cout << "Equipment not found\n";
    }

    // --- Estado final general ---
    std::cout << "\n=== FINAL CHECK ===\n";
    for (auto* equipment : equipments) {
        std::cout << equipment->getId()
                  << " | ";
        equipment->specificCheck();
    }
    
    // --- Creación de Archivo ---
    FileLogger* logger = new FileLogger("simulation_log.txt");
    ReportGenerator* reportGen = new ReportGenerator("final_report.txt");

    try {
        std::cout << "\n=== SISTEMA DE PLANIFICACION DE MANTENIMIENTO ===\n";

        // 1. Crear el inventario vacío
        std::vector<Equipment*> inventory;

        // 2. CARGA DE DATOS (Usando el método estático correctamente)
        DataLoader::load("data/equipos.txt", inventory);
        DataLoader::load("data/incidencias.txt", inventory);

        std::cout << "Datos cargados exitosamente. Equipos en inventario: " << inventory.size() << "\n";

        // 3. INICIALIZACION DEL ORQUESTADOR
        // IMPORTANTE: Asegúrate de que tu constructor en MaintenancePlannerSystem.h 
        // reciba estos parámetros en este orden. Si pide un puntero a sorter, usa &sorter.
        MaintenancePlannerSystem system(&sorter, logger, reportGen);

        // 4. SIMULACION
        system.runSimulation();

        std::cout << "\nSimulacion completada. Revise los archivos .txt para ver la evidencia.\n";

    }
    catch (const InvalidFile& e) {
        std::cerr << "ERROR CRITICO DE CARGA: " << e.what() << std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Error inesperado: " << e.what() << std::endl;
        return 1;
    }

    // Limpieza de memoria
    delete logger;
    delete reportGen;

    return 0;
}