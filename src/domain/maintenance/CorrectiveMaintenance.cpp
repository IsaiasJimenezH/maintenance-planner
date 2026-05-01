//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/maintenance/CorrectiveMaintenance.h"
#include "../../../include/domain/equipment/ComputerEquipment.h"
#include "../../../include/domain/equipment/LaboratoryEquipment.h"



void CorrectiveMaintenance::execute(Equipment& equipment) {//PREGUNTAR
    equipment.performMaintenance();
    equipment.specificCheck();
    equipment.performMaintenance();

    // Safe downcasting with dynamic_cast
    if (auto* lab = dynamic_cast<LaboratoryEquipment*>(&equipment)) {
        lab->calibrateSensor();
    }
}
std::string CorrectiveMaintenance::name() const { return "CorrectiveMaintenance"; }