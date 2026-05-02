//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include "../../include/app/MaintenancePlannerSystem.h"

#include "exceptions/InvalidFile.h"
using namespace std;
#include "domain/maintenance/MaintenanceScheduler.h"


MaintenancePlannerSystem::MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg) : sorter(s), logger(log), reportGen(rg) {}


void MaintenancePlannerSystem:: setEquipment(const std::vector<Equipment*>& eq) {
    equipmentList = eq;
}

void MaintenancePlannerSystem::runSimulation() {
    logger->log("Starting simulation...");

for (int dia=1; dia<=30; dia++) {
    logger->log("---DAY "+std::to_string(dia)+"---");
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
    sorter->sortByPriority(attended);

//aplicar mantenimiento a los equipments
    MaintenanceScheduler ms;
    for (Equipment* eq : attended) {
        auto strategy= ms.chooseStrategy(*eq);
        try {
            logger->log("Manteinance: " + eq->getId() +
            "| Strategy: " + strategy->name() +
            "| Priority: " + std::to_string(eq->calculatePriority())

        );
        }catch (InvalidFile &e) {
            cerr<<"Error: "<<e.what()<<endl;

        }


        // for (Equipment* eq : equipmentList) {
        //     if (eq->getInactiveTime() > 0) {
        //         eq->increaseInactiveTime();
        //     }
        // }

        //implementacion del logger de eventos
        strategy->execute(*eq);
        eq->resetInactiveTime(); //quitar si realmente no es necesario
    }

//hayq ue loggear esto
    int backlog= equipmentList.size() -attended.size(); // el backlog es la cantidad de equipments que quedan sin mantenimiento
    std::string riskLevel = calculateSimulationRisk();
    //llamar logger.....
    cout<<endl;
    cout<<"DAILY Report"<<endl;

    reportGen->generateDailyReport(dia, attended, backlog, riskLevel);

    logger->log("Backlog: " + std::to_string(backlog) +
                " | Riesgo global: " + riskLevel);


}
    logger->log("Simulacion completada.");
}

string MaintenancePlannerSystem::calculateSimulationRisk() {
    double total=0;
    for (const Equipment* eq : equipmentList) {
        total+= eq->getCondition();
    }
    double averageCondition = total/equipmentList.size();
    if (averageCondition <= 3.0) return "CRITIC";
    if (averageCondition <= 5.0) return "HIGH";
    if (averageCondition <= 8.0) return "MEDIUM";
    return "LOW";


}
