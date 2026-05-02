//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include <utility>
#include <iostream>
#include<sstream>
using namespace std;
#include "../../../include/domain/equipment/LaboratoryEquipment.h"


LaboratoryEquipment::LaboratoryEquipment(const std::string &id, const std::string &name, const double condition,
    double criticality, std::string calibrationDate): Equipment(id,name,condition,criticality),calibrationDate_(std::move(calibrationDate)) {
}

void LaboratoryEquipment::performMaintenance() {
    condition += 15.0;
    if (condition > 100.0) {
        condition = 100.0;
    }
    resetInactiveTime();
}

std::string LaboratoryEquipment::getType() const {
    return "Laboratory Equipment";
}

void LaboratoryEquipment::specificCheck() {
    if (condition < 20.0) {
        std::cout << "CRITICAL: sensor out of range, replacement required" << std::endl;
    }
    else if (condition < 50.0) {
        std::cout << "DEGRADED: calibration expired since " << calibrationDate_ << std::endl;
    }
    else if (activeIncidents > 2) {
        std::cout << "ALERT: multiple measurement failures detected" << std::endl;
    }
    else {
        std::cout << "NORMAL: sensor calibrated, last calibration " << calibrationDate_ << std::endl;
    }
}

void LaboratoryEquipment::deteriorate() {
    double degradacion = 3.0 + (criticality * 0.6);
    if (activeIncidents > 0) {
        degradacion += activeIncidents * 2.0;
    }
    condition -= degradacion;
    if (condition < 0.0) condition = 0.0;
}

std::string LaboratoryEquipment::getCalibrationDate() const {
    return calibrationDate_;
}


void LaboratoryEquipment:: calibrateSensor() {
    if (condition < 60.0) {
        condition += 7.0;
        if (condition > 100.0) {
            condition = 100.0;
        }
    }
}

std::string LaboratoryEquipment::getAllInfo() {
    stringstream s;
    s<<"ID: "<<this->id_<<endl;
    s<<"Name: "<<this->name_<<endl;
    s<<"Type: "<<this->getType()<<endl;
    s<<"Condition: "<<condition<<endl;
    s<<"Criticality: "<<criticality<<endl;
    s<<"Calibration Date: "<<calibrationDate_<<endl;

    return s.str();

}
