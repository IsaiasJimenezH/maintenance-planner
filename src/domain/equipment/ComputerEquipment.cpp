//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/equipment/ComputerEquipment.h"

#include <iostream>

ComputerEquipment::ComputerEquipment(const std::string &id, const std::string &name, double estado, double crticidad,
                                     const std::string &osVersion): Equipment(id, name, estado, crticidad), osVersion_(osVersion) {

}

std::string ComputerEquipment::getType() const {
    return "Computer Equipment";
}

void ComputerEquipment::specificCheck() {

if (estado_ < 20.0)
     std::cout<<"CRITICO: sistema inestable, riesgo de fallo total"<<std::endl;
if (estado_ < 50.0)
      std::cout<<"DEGRADADO: rendimiento bajo, SO version=" + osVersion_<<std::endl;
if (incidenciasActivas > 3)
      std::cout<<"ALERTA: multiples incidencias activas en SO " + osVersion_<<std::endl;

  std::cout<<"NORMAL: sistema operativo " + osVersion_ + " funcionando correctamente"<<std::endl;
}
void ComputerEquipment::degradar() {
    double degradacion = 1.5 + (criticidad * 0.3); //tasa de degradacion base es 1,5, entre mas critico sea el eqiupment se degrada mas

    if (osVersion_ == "old") {
        degradacion += 2.0;
    }

    if (incidenciasActivas > 0) {
        degradacion += incidenciasActivas ;
    }

    estado_ -= degradacion;

    if (estado_ < 0.0) {
        estado_ = 0.0;
    }
}


std::string ComputerEquipment::getOsVersion() {
    return osVersion_;
}
