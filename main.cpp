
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