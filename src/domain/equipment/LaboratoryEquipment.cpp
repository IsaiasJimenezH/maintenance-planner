//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/equipment/LaboratoryEquipment.h"

LaboratoryEquipment::LaboratoryEquipment(const std::string& id, const std::string& name, double estado, const std::string& calibrationDate) : Equipment(id, name, estado), calibrationDate_(calibrationDate) {}

std::string LaboratoryEquipment::getType() const {
    return "LaboratoryEquipment";
}

void LaboratoryEquipment::specificCheck() {
    calibrateSensor();
}

void LaboratoryEquipment::applyMaintenanceEffect() {
    estado_ += 15.0;
    if (estado_ > 100.0) {
        estado_ = 100.0;
    }
}

void LaboratoryEquipment:: calibrateSensor() {
    if (estado_ < 60.0) {
        estado_ += 7.0;
        if (estado_ > 100.0) {
            estado_ = 100.0;
        }
    }
}
