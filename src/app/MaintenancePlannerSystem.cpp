//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include "../../include/app/MaintenancePlannerSystem.h"


MaintenancePlannerSystem::MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg) : sorter(s), logger(log), reportGen(rg) {}


void MaintenancePlannerSystem:: setEquipment(const std::vector<Equipment*>& eq) {
    equipmentList = eq;
}

void MaintenancePlannerSystem::runSimulation() {
    logger->log("Iniciando simulacion de 30 dias...");

    for (int i = 0; i < 3 && i < equipmentList.size(); ++i) {
        Equipment* eq = equipmentList[i];
        MaintenanceStrategy* strategy = nullptr;


        if (eq->getActiveIncidents() > 0) {

            strategy = new CorrectiveMaintenance();
        }
        else {
            // Si solo está desgastado, usamos la preventiva
            strategy = new PreventiveMaintenance();
        }


        if (strategy != nullptr) {
            strategy->execute(*eq);
            delete strategy; // Limpieza de memoria
        }
    }
}