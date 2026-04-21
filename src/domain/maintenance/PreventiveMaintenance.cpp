//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/maintenance/PreventiveMaintenance.h"

void PreventiveMaintenance::execute(Equipment &equipment) {
    equipment.performMaintenance();
}

std::string PreventiveMaintenance::name() const { return "PreventiveMaintenance"; }
