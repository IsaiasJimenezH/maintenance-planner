//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/maintenance/EmergencyMaintenance.h"

void EmergencyMaintenance::execute(Equipment &equipment) {
    equipment.performMaintenance();
    equipment.resolveAllIncidentsAfterMaintenance();
    equipment.specificCheck();
}

std::string EmergencyMaintenance::name() const { return "EmergencyMaintenance"; }
