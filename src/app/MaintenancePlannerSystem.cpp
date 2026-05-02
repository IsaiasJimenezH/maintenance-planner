//
// Created by Isaías Jiménez Herrera on 10/4/26.
//
#include "../../include/app/MaintenancePlannerSystem.h"

#include <iostream>
#include "domain/equipment/Equipment.h"
#include "domain/incident/Incident.h"
#include "domain/maintenance/MaintenanceScheduler.h"
#include "exceptions/InconsistentOperation.h"
using namespace std;


MaintenancePlannerSystem::MaintenancePlannerSystem(EquipmentSorter* s, ILogger* log, ReportGenerator* rg)
    : sorter(s), logger(log), reportGen(rg), currentDay(0) {
    if (s == nullptr || log == nullptr || rg == nullptr) {
        throw InconsistentOperation("MaintenancePlannerSystem received null dependency.");
    }
}

void MaintenancePlannerSystem:: setEquipment(const std::vector<Equipment*>& eq) {
    equipmentList = eq;
}

void MaintenancePlannerSystem::setIncidents(const std::vector<Incident*>& incidents) {
    incidentList = incidents;
}


void MaintenancePlannerSystem::activateIncidentsForDay(int day) {

    for (Incident* incident : incidentList) {
        if (incident != nullptr &&
            !incident->isActive() &&
            incident->getAppearanceDay() == day &&
            incident->getEquipment() != nullptr) {
            incident->setActive(true);
            incident->getEquipment()->addIncident(incident);
            logger->log(
                 "Incident activated: " + incident->getId() +
                        " | Equipment: " + incident->getEquipment()->getId() +
                        " | Day: " + std::to_string(day)
            );
            }
    }
}

bool MaintenancePlannerSystem::isAttended(Equipment* equipment, const std::vector<Equipment*>& attended) const {
    for (Equipment* eq : attended) {
        if (eq == equipment) {
            return true;
        }
    }

    return false;
}

void MaintenancePlannerSystem::runSimulation() {
    if (equipmentList.empty()) {
        throw InconsistentOperation("No equipments loaded for simulation.");
    }

    logger->log("Starting 30-day simulation...");

    for (currentDay = 1; currentDay <= 30; ++currentDay) {
        logger->log("=== DAY " + std::to_string(currentDay) + " ===");

        // 1. Activar incidencias del día
        activateIncidentsForDay(currentDay);

        // 2. Degradar todos los equipos
        for (Equipment* eq : equipmentList) {
            eq->deteriorate();
        }

        // 3 y 4. Calcular prioridad y ordenar
        sorter->sortByPriority(equipmentList);

        // 5. Seleccionar top 3
        std::vector<Equipment*> attended;
        const int dailyCapacity = std::min(3, static_cast<int>(equipmentList.size()));
        for (int i = 0; i < dailyCapacity; ++i) {
            attended.push_back(equipmentList[i]);
        }

        // 6. Aplicar mantenimiento
        MaintenanceScheduler scheduler;
        for (Equipment* eq : attended) {
            auto strategy = scheduler.chooseStrategy(*eq);
            logger->log(
                "Assigned: " + eq->getId() +
                " | Strategy: " + strategy->name() +
                " | Priority: " + std::to_string(eq->calculatePriority()) +
                " | Condition before: " + std::to_string(eq->getCondition())
            );
            strategy->execute(*eq);

            logger->log(
                "Completed: " + eq->getId() +
                " | Condition after: " + std::to_string(eq->getCondition()) +
                " | Active incidents: " + std::to_string(eq->getActiveIncidents())
            );
        }

        // 7. Actualizar tiempo inactivo

        for (Equipment* eq : equipmentList) {
            if (isAttended(eq, attended)) {
                eq->resetInactiveTime();
            } else {
                eq->increaseInactiveTime();
            }
        }

        // 8. Recalcular backlog y riesgo

        int backlog = static_cast<int>(equipmentList.size()) - static_cast<int>(attended.size());
        std::string riskLevel = calculateSimulationRisk();

        // Construir lista de equipos pendientes

        std::vector<Equipment*> pending;
        for (Equipment* eq : equipmentList) {
            if (!isAttended(eq, attended)) {
                pending.push_back(eq);
            }
        }

        // 9. Registrar día

        reportGen->generateDailyReport(currentDay, attended, pending, backlog, riskLevel);
        logger->log(
            "Backlog: " + std::to_string(backlog) + " | Global risk: " + riskLevel
        );
    }
    logger->log("Simulation completed.");
}


string MaintenancePlannerSystem::calculateSimulationRisk() const{
    if (equipmentList.empty()) {
        throw InconsistentOperation("Cannot calculate risk without equipments.");
    }

    double totalCondition=0.0;
    int totalActiveIncidents = 0;
    for (const Equipment* eq : equipmentList) {
        totalCondition += eq->getCondition();
        totalActiveIncidents += eq->getActiveIncidents();
    }
    double averageCondition = totalCondition / static_cast<double>(equipmentList.size());

    if (averageCondition <= 30.0 || totalActiveIncidents >= 120) return "CRITICAL";
    if (averageCondition <= 50.0 || totalActiveIncidents >= 80) return "HIGH";
    if (averageCondition <= 70.0 || totalActiveIncidents >= 40) return "MEDIUM";
    return "LOW";


}
