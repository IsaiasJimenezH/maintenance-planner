//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_APPLICATION_H
#define PROYECTO01_APPLICATION_H


#include <vector>
#include <string>
#include "../services/logging/ILogger.h"
#include "../services/persistence/ReportGenerator.h"
#include "../services/sorting/EquipmentSorter.h"

class Equipment;
class Incident;

class MaintenancePlannerSystem {
private: 
    std::vector<Equipment*> equipmentList;
    std::vector<Incident*> incidentList;

    ILogger* logger;
    ReportGenerator* reportGen;
    EquipmentSorter* sorter;
    int currentDay;

    void activateIncidentsForDay(int day);
    bool isAttended(Equipment* equipment, const std::vector<Equipment*>& attended) const;

public:
    MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg);
    void setEquipment(const std::vector<Equipment*>& eq);
    void setIncidents(const std::vector<Incident*>& incidents);
    void runSimulation();
    std::string calculateSimulationRisk() const;


};


#endif //PROYECTO01_APPLICATION_H