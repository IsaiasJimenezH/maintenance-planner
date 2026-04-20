//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include <utility>

#include "../../../include/domain/equipment/LaboratoryEquipment.h"


LaboratoryEquipment::LaboratoryEquipment(const std::string &id, const std::string &name, const double estado,
    double criticidad, std::string calibrationDate): Equipment(id,name,estado,criticidad),calibrationDate_(std::move(calibrationDate)) {
}

std::string LaboratoryEquipment::getType() const {
    return "LaboratoryEquipment";
}

void LaboratoryEquipment::specificCheck() {
    if (estado_ < 20.0)
        std::cout<< "CRITICO: sensor fuera de rango, requiere reemplazo"<<std::endl;
    if (estado_ < 50.0)
        std::cout<< "DEGRADADO: calibracion vencida desde " + calibrationDate_<<std::endl;
    if (incidenciasActivas > 2)
        std::cout<< "ALERTA: multiples fallas de medicion detectadas"<<std::endl;
    else
    std::cout<< "NORMAL: sensor calibrado, ultima calibracion " + calibrationDate_<<std::endl;
}

void LaboratoryEquipment::degradar() {
    double degradacion = 3.0 + (criticidad * 0.6);
    if (incidenciasActivas > 0) {
        degradacion += incidenciasActivas * 2.0;
    }
    estado_ -= degradacion;
    if (estado_ < 0.0) estado_ = 0.0;
}

std::string LaboratoryEquipment::getCalibrationDate() const {
    return calibrationDate_;
}


void LaboratoryEquipment:: calibrateSensor() {
    if (estado_ < 60.0) {
        estado_ += 7.0;
        if (estado_ > 100.0) {
            estado_ = 100.0;
        }
    }
}
