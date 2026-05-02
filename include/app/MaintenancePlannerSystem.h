//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_APPLICATION_H
#define PROYECTO01_APPLICATION_H


#include <vector>
#include "../services/logging/ILogger.h"
#include "../services/persistence/ReportGenerator.h"
#include "../services/sorting/EquipmentSorter.h"
#include <algorithm>
#include "../domain/maintenance/MaintenanceStrategy.h"
#include "../domain/maintenance/PreventiveMaintenance.h"
#include "../domain/maintenance/CorrectiveMaintenance.h"
#pragma once 

class Equipment; 

class MaintenancePlannerSystem {
private: 
    std::vector<Equipment*> equipmentList;
    ILogger* logger;
    ReportGenerator* reportGen;
    int currentDay;

    EquipmentSorter* sorter; 

public:
    MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg);
    void setEquipment(const std::vector<Equipment*>& eq);
    void runSimulation();
    std::string calculateSimulationRisk();


};


#endif //PROYECTO01_APPLICATION_H