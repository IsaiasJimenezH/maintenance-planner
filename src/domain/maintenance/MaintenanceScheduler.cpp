//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/maintenance/MaintenanceScheduler.h"
#include "../../../include/domain/maintenance/PreventiveMaintenance.h"
#include "../../../include/domain/maintenance/CorrectiveMaintenance.h"
#include "../../../include/domain/maintenance/EmergencyMaintenance.h"

std::unique_ptr<MaintenanceStrategy> MaintenanceScheduler::chooseStrategy(Equipment& equipment) {
    if (equipment.getCondition() < 40.0) {
        return std::make_unique<EmergencyMaintenance>();
    }
    if (equipment.getCondition() < 70.0) {
        return std::make_unique<CorrectiveMaintenance>();
    }
    return std::make_unique<PreventiveMaintenance>();
}

void MaintenanceScheduler::assignMaintenance(Equipment& equipment) {
    auto strategy = chooseStrategy(equipment);
    strategy->execute(equipment);

}