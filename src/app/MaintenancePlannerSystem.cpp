//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include "../../include/app/MaintenancePlannerSystem.h"

#include "domain/maintenance/MaintenanceScheduler.h"


MaintenancePlannerSystem::MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg) : sorter(s), logger(log), reportGen(rg) {}


void MaintenancePlannerSystem:: setEquipment(const std::vector<Equipment*>& eq) {
    equipmentList = eq;
}

void MaintenancePlannerSystem::runSimulation() {
    logger->log("Iniciando simulacion de 30 dias...");

for (int dia=1; dia<=30; dia++) {
    logger->log("---DIA "+std::to_string(dia)+"---");
//degradamos cada equipo
    for (Equipment* eq : equipmentList) {
        eq->deteriorate();
        eq->increaseInactiveTime(); //es necesario??
    }
    //ordenamos por las priooridades
    sorter->sortByPriority(equipmentList);
    // elegimos top 3 y los agregamos al vector de prioridades
    std::vector<Equipment*> attended;
    for (Equipment* eq : equipmentList) {
        if (attended.size()<3) {
            attended.push_back(eq);
        }else {
            break;
        }
    }
//aplicar mantenimiento a los equipments
    MaintenanceScheduler ms;
    for (Equipment* eq : attended) {
        auto strategy= ms.chooseStrategy(*eq);

        //implementacion del logger de eventos
        strategy->execute(*eq);
        eq->resetInactiveTime(); //quitar si realmente no es necesario
    }

//hayq ue loggear esto
    int backlog= equipmentList.size() -attended.size(); // el backlog es la cantidad de equipments que quedan sin mantenimiento
    //llamar logger.....




}

}

string MaintenancePlannerSystem::calculateSimulationRisk() {
    double total=0;
    for (const Equipment* eq : equipmentList) {
        total+= eq->calculatePriority();
    }
    double averagePriority = total/equipmentList.size();
    if (averagePriority >= 8.0) return "CRITIC";
    if (averagePriority >= 5.0) return "HIGH";
    if (averagePriority >= 3.0) return "MEDIUM";
    return "LOW";

}
