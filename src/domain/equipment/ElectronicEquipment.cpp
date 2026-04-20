//
// Created by isaac on 19/04/2026.
//

#include "../../../include/domain/equipment/ElectronicEquipment.h"

ElectronicEquipment::ElectronicEquipment(const std::string &id, const std::string &name, double estado,
    const std::string &powerStatus) :Equipment(id,name,estado),powerStatus(powerStatus){
}

std::string ElectronicEquipment::getType() const {
    return "Electronic Equipment";
}

void ElectronicEquipment::specificCheck() {
regulatePowerStatus();
}

void ElectronicEquipment::applyMaintenanceEffect() {
    // Se estabiliza el sistema
    powerStatus = "stable";

    estado_ += 10;
    if (estado_ > 100) estado_ = 100;

}

void ElectronicEquipment::regulatePowerStatus() {
    if (powerStatus == "unstable") {
        estado_ += 4.0;
        powerStatus = "stable";
    }
    else if (powerStatus == "overloaded") {
        estado_ += 2.0;
        powerStatus = "unstable";
    }

    if (estado_ > 100.0) {
        estado_ = 100.0;
    }
}


