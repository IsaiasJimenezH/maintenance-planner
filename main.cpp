/*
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
#include"exceptions/InvalidFile.h"
#include <filesystem>

int main() {
    // try {
    //     auto equipments = DataLoader::loadEquipmentsFromFile("data.txt");
    //
    //     std::cout << "Equipos cargados: " << equipments.size() << "\n";
    //     for (auto& eq : equipments) {
    //         std::cout << eq->getId() << " | " << eq->getName() << "\n";
    //     }
    //
    // } catch (const InvalidFile& e) {
    //     std::cerr << "Error de archivo: " << e.what() << "\n";
    // } catch (const InvalidFormat& e) {
    //     std::cerr << "Error de formato: " << e.what() << "\n";
    // } catch (const std::exception& e) {
    //     std::cerr << "Error inesperado: " << e.what() << "\n";
    // }



    // --- Crear equipos ---

    ComputerEquipment pc1("EQ-001", "PC Laboratorio A", 8.0, 7.0, "Ubuntu 22.04");
    ComputerEquipment pc2("EQ-002", "PC Laboratorio B", 3.0, 6.0, "Windows 10");
    ComputerEquipment pc3("EQ-003", "PC Laboratorio C", 5.0, 8.0, "Fedora 39");
    ComputerEquipment pc4("EQ-004", "PC Laboratorio D", 9.0, 4.0, "Windows 11");
    ComputerEquipment pc5("EQ-005", "PC Laboratorio E", 2.0, 9.0, "Ubuntu 20.04");
    ComputerEquipment pc6("EQ-006", "Servidor de datos", 4.0, 10.0, "Debian 12");
    ComputerEquipment pc7("EQ-007", "Estacion de trabajo A", 7.0, 5.0, "macOS Ventura");
    ComputerEquipment pc8("EQ-008", "Estacion de trabajo B", 6.0, 6.0, "Windows 10");
    ComputerEquipment pc9("EQ-009", "Laptop de docente A", 8.0, 3.0, "Ubuntu 22.04");
    ComputerEquipment pc10("EQ-010", "Laptop de docente B", 3.0, 7.0, "Windows 11");

    // --- Equipos de laboratorio ---
    LaboratoryEquipment sensor1("EQ-011", "Sensor de temperatura",   6.0,  9.0, "2025-01-15");
    LaboratoryEquipment sensor2("EQ-012", "Sensor de presion",       2.0, 10.0, "2024-11-20");
    LaboratoryEquipment sensor3("EQ-013", "Sensor de humedad",       5.0,  7.0, "2025-03-10");
    LaboratoryEquipment cent1  ("EQ-014", "Centrifuga principal",    9.0,  5.0, "2026-01-05");
    LaboratoryEquipment cent2  ("EQ-015", "Centrifuga auxiliar",     4.0,  8.0, "2024-09-30");
    LaboratoryEquipment micro1 ("EQ-016", "Microscopio optico A",    7.0,  6.0, "2025-06-20");
    LaboratoryEquipment micro2 ("EQ-017", "Microscopio electronico", 1.0, 10.0, "2024-07-14");
    LaboratoryEquipment balan1 ("EQ-018", "Balanza analitica A",     5.0,  7.0, "2025-02-28");
    LaboratoryEquipment balan2 ("EQ-019", "Balanza analitica B",     8.0,  4.0, "2026-03-01");
    LaboratoryEquipment horno1 ("EQ-020", "Horno de secado",         3.0,  9.0, "2024-12-10");

    // --- Crear incidencias ---
    Incident inc1("INC-001", "Disk failure", Severity::HIGH, 1);
    Incident inc2("INC-002", "Sensor miscalibrated", Severity::CRITICAL, 1);
    Incident inc3("INC-003", "Slow system response", Severity::MEDIUM, 2);
    Incident inc4("INC-004", "Measurement instability", Severity::HIGH, 2);

    cent1.addIncident(&inc1);
    cent1.addIncident(&inc2);
    cent1.addIncident(&inc3);
    cent1.addIncident(&inc4);
    EquipmentSorter sorter;
    auto* logger = new FileLogger("simulation_log.txt");
    auto* reportGen = new ReportGenerator("simulation_report.txt");

    // 2. Crear el sistema
    MaintenancePlannerSystem system(&sorter, logger, reportGen);

    // 3. Cargar los equipos que ya tenés creados a mano


// --- Colección polimórfica ---
std::vector<Equipment*> inventory;
inventory.push_back(&pc1);
inventory.push_back(&pc2);
inventory.push_back(&pc3);
inventory.push_back(&pc4);
inventory.push_back(&pc5);
inventory.push_back(&pc6);
inventory.push_back(&pc7);
inventory.push_back(&pc8);
inventory.push_back(&pc9);
inventory.push_back(&pc10);
inventory.push_back(&sensor1);
inventory.push_back(&sensor2);
inventory.push_back(&sensor3);
inventory.push_back(&cent1);
inventory.push_back(&cent2);
inventory.push_back(&micro1);
inventory.push_back(&micro2);
inventory.push_back(&balan1);
inventory.push_back(&balan2);
inventory.push_back(&horno1);

    system.setEquipment(inventory);

    // 4. Correr la simulación
    system.runSimulation();

    // // --- Asociar incidencias ---
    // pc1.addIncident(&inc1);
    // sensor1.addIncident(&inc2);
    // pc2.addIncident(&inc3);
    // sensor2.addIncident(&inc4);
    //
    // // --- Colección polimórfica ---
    // std::vector<Equipment*> equipments;
    // equipments.push_back(&pc1);
    // equipments.push_back(&sensor1);
    // equipments.push_back(&pc2);
    // equipments.push_back(&sensor2);
    //
    // std::cout << "=== INITIAL STATE ===\n";
    // for (const auto* equipment : equipments) {
    //     std::cout << equipment->getId()
    //               << " | type=" << equipment->getType()
    //               << " | condition=" << equipment->getCondition()
    //               << " | priority=" << equipment->calculatePriority()
    //               << '\n';
    // }
    //
    // // --- Simular deterioro de 2 dias ---
    // std::cout << "\n=== DETERIORATION FOR 2 DAYS ===\n";
    // for (int day = 1; day <= 2; ++day) {
    //     std::cout << "Day " << day << '\n';
    //     for (auto* equipment : equipments) {
    //         equipment->deteriorate();
    //         equipment->increaseInactiveTime();
    //
    //         std::cout << "  " << equipment->getId()
    //                   << " | condition=" << equipment->getCondition()
    //                   << " | priority=" << equipment->calculatePriority()
    //                   << " | inactiveTime=" << equipment->getInactiveTime()
    //                   << '\n';
    //     }
    // }
    //
    // // --- Ordenar por prioridad (algoritmo propio) ---
    // EquipmentSorter sorter;
    // sorter.sortByPriority(equipments);
    //
    // std::cout << "\n=== SORTED BY PRIORITY ===\n";
    // for (const auto* equipment : equipments) {
    //     std::cout << equipment->getId()
    //               << " | priority=" << equipment->calculatePriority()
    //               << " | condition=" << equipment->getCondition()
    //               << '\n';
    // }
    //
    // // --- Aplicar scheduler + strategy a los 2 más prioritarios ---
    // MaintenanceScheduler scheduler;
    //
    // std::cout << "\n=== APPLYING MAINTENANCE TO TOP 2 ===\n";
    // for (int i = 0; i < 2; ++i) {
    //     Equipment* equipment = equipments[i];
    //
    //     std::cout << "Before -> "
    //               << equipment->getId()
    //               << " | condition=" << equipment->getCondition()
    //               << " | priority=" << equipment->calculatePriority()
    //               << '\n';
    //
    //     auto strategy = scheduler.chooseStrategy(*equipment);
    //     std::cout << "  Strategy selected: " << strategy->name() << '\n';
    //
    //     strategy->execute(*equipment);
    //
    //     std::cout << "After  -> "
    //               << equipment->getId()
    //               << " | condition=" << equipment->getCondition()
    //               << " | priority=" << equipment->calculatePriority()
    //               << '\n';
    // }
    //
    // // --- Buscar por ID (búsqueda binaria) ---
    // std::sort(equipments.begin(), equipments.end(),
    //           [](Equipment* a, Equipment* b) {
    //               return a->getId() < b->getId();
    //           });
    //
    // EquipmentSearcher searcher;
    // Equipment* found = searcher.binarySearchById(equipments, "EQ-002");
    //
    // std::cout << "\n=== BINARY SEARCH BY ID ===\n";
    // if (found != nullptr) {
    //     std::cout << "Found equipment: "
    //               << found->getId()
    //               << " | type=" << found->getType()
    //               << " | condition=" << found->getCondition()
    //               << '\n';
    // } else {
    //     std::cout << "Equipment not found\n";
    // }
    //
    // // --- Estado final general ---
    // std::cout << "\n=== FINAL CHECK ===\n";
    // for (auto* equipment : equipments) {
    //     std::cout << equipment->getId()
    //               << " | ";
    //     equipment->specificCheck();
    // }
    //
    // // --- Creación de Archivo ---
    // FileLogger* logger = new FileLogger("simulation_log.txt");
    // ReportGenerator* reportGen = new ReportGenerator("final_report.txt");
    //
    // try {
    //     std::cout << "\n=== SISTEMA DE PLANIFICACION DE MANTENIMIENTO ===\n";
    //
    //     // 1. Crear el inventario vacío
    //     std::vector<Equipment*> inventory;
    //
    //     // 2. CARGA DE DATOS (Usando el mé
    //     DataLoader::load("data/equipos.txt", inventory);
    //     DataLoader::load("data/incidencias.txt", inventory);
    //
    //     std::cout << "Datos cargados exitosamente. Equipos en inventario: " << inventory.size() << "\n";
    //
    //     // 3. INICIALIZACION DEL ORQUESTADOR
    //     // IMPORTANTE: Asegúrate de que tu constructor en MaintenancePlannerSystem.h
    //     // reciba estos parámetros en este orden. Si pide un puntero a sorter, usa &sorter.
    //     MaintenancePlannerSystem system(&sorter, logger, reportGen);
    //
    //     // 4. SIMULACION
    //     system.runSimulation();
    //
    //     std::cout << "\nSimulacion completada. Revise los archivos .txt para ver la evidencia.\n";
    //
    // }
    // catch (const InvalidFile& e) {
    //     std::cerr << "ERROR CRITICO DE CARGA: " << e.what() << std::endl;
    //     return 1;
    // }
    // catch (const std::exception& e) {
    //     std::cerr << "Error inesperado: " << e.what() << std::endl;
    //     return 1;
    // }
    //
    // // Limpieza de memoria
    // delete logger;
    // delete reportGen;

    return 0;
}


#include <iostream>
#include <vector>
#include <memory>

#include "services/persistence/DataLoader.h"
#include "domain/equipment/Equipment.h"
#include "domain/incident/Incident.h"

int main() {
    try {
        auto equipmentsOwned = DataLoader::loadEquipmentsFromFile("equipments.txt");

        std::vector<Equipment*> equipmentPtrs;
        for (auto& equipment : equipmentsOwned) {
            equipmentPtrs.push_back(equipment.get());
        }

        auto incidentsOwned = DataLoader::loadIncidentsFromFile("incidents.txt", equipmentPtrs);

        std::cout << "=== EQUIPMENTS LOADED ===" << std::endl;
        for (Equipment* equipment : equipmentPtrs) {
            std::cout << equipment->getAllInfo() << std::endl;
            std::cout << "Active incidents: " << equipment->getActiveIncidents() << std::endl;
            std::cout << "------------------------" << std::endl;
        }

        std::cout << "\n=== INCIDENTS LOADED ===" << std::endl;
        for (const auto& incident : incidentsOwned) {
            std::cout << incident->toStringIncident() << std::endl;
            std::cout << "------------------------" << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}

*/
#include <iostream>
#include <vector>
#include <memory>
#include <fstream>
#include <algorithm>

#include "services/persistence/DataLoader.h"
#include "services/logging/FileLogger.h"
#include "services/persistence/ReportGenerator.h"
#include "services/sorting/EquipmentSorter.h"
#include "services/search/EquipmentSearcher.h"
#include "app/MaintenancePlannerSystem.h"
#include "domain/equipment/Equipment.h"
#include "domain/incident/Incident.h"

int main() {
    try {
        std::ofstream("simulation_log.txt", std::ios::trunc).close();
        std::ofstream("simulation_report.txt", std::ios::trunc).close();

        auto equipmentsOwned = DataLoader::loadEquipmentsFromFile("../data/equipments.txt");
        std::vector<Equipment*> equipmentPtrs;
        for (auto& equipment : equipmentsOwned) {
            equipmentPtrs.push_back(equipment.get());
        }

        auto incidentsOwned = DataLoader::loadIncidentsFromFile("../data/incidents.txt", equipmentPtrs);
        std::vector<Incident*> incidentPtrs;
        for (auto& incident : incidentsOwned) {
            incidentPtrs.push_back(incident.get());
        }

        EquipmentSorter sorter;
        FileLogger logger("simulation_log.txt");
        ReportGenerator reportGen("simulation_report.txt");

        MaintenancePlannerSystem system(&sorter, &logger, &reportGen);
        system.setEquipment(equipmentPtrs);
        system.setIncidents(incidentPtrs);

        system.runSimulation();

        std::vector<Equipment*> equipmentsById = equipmentPtrs;

        std::sort(equipmentsById.begin(), equipmentsById.end(),
            [](Equipment* a, Equipment* b) {
                return a->getId() < b->getId();
            });

        EquipmentSearcher searcher;
        Equipment* found = searcher.binarySearchById(equipmentsById, "EQ-050");

        if (found != nullptr) {
            std::cout << "\n=== SEARCH RESULT ===" << std::endl;
            std::cout << found->getAllInfo() << std::endl;
        } else {
            std::cout << "\n=== SEARCH RESULT ===" << std::endl;
            std::cout << "Equipment EQ-050 not found." << std::endl;
        }

        std::cout << "\nSimulation finished successfully." << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}