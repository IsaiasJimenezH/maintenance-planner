//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/equipment/ComputerEquipment.h"

ComputerEquipment::ComputerEquipment(const std::string& id, const std::string& name, double estado, const std::string& osVersion): Equipment(id, name, estado),osVersion_(osVersion) {}

std::string ComputerEquipment::getType() const {
    return "ComputerEquipment";
}

void ComputerEquipment::specificCheck() {
    runDiagnostics();
}

void ComputerEquipment::applyMaintenanceEffect() {
    estado_ += 10.0;
    if (estado_ > 100.0) {
        estado_ = 100.0;
    }

}

void ComputerEquipment::runDiagnostics() {
    if (estado_ < 50.0) {
        estado_ += 5.0;
        if (estado_ > 100.0) {
            estado_ = 100.0;
        }
    }
}