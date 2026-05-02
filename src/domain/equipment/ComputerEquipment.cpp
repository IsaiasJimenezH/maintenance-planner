//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/equipment/ComputerEquipment.h"

#include <iostream>
#include<sstream>
using namespace std;
ComputerEquipment::ComputerEquipment(const std::string &id, const std::string &name, double condition, double criticality,
                                     const std::string &osVersion): Equipment(id, name, condition, criticality), osVersion_(osVersion) {

}

void ComputerEquipment::performMaintenance() {
    condition += 10.0;
    if (condition > 100.0) {
        condition = 100.0;
    }

    resetInactiveTime();
}

std::string ComputerEquipment::getType() const {
    return "Computer Equipment";
}

void ComputerEquipment::specificCheck() {

    if (condition < 20.0) {
        std::cout << "CRITICAL: system unstable, risk of total failure" << std::endl;
    }
    else if (condition < 50.0) {
        std::cout << "DEGRADED: low performance, OS version = " << osVersion_ << std::endl;
    }
    else if (activeIncidents > 3) {
        std::cout << "ALERT: multiple active incidents in OS " << osVersion_ << std::endl;
    }
    else {
        std::cout << "NORMAL: operating system " << osVersion_ << " running correctly" << std::endl;
    }
}
void ComputerEquipment::deteriorate() {
    double degradacion = 1.5 + (criticality * 0.3); //tasa de degradacion base es 1,5, entre mas critico sea el eqiupment se degrada mas

    if (osVersion_ == "old") {
        degradacion += 2.0;
    }

    if (activeIncidents > 0) {
        degradacion += activeIncidents ;
    }

    condition -= degradacion;

    if (condition < 0.0) {
        condition = 0.0;
    }
}


std::string ComputerEquipment::getOsVersion() const {
    return osVersion_;
}

std::string ComputerEquipment::getAllInfo() {
    stringstream s;
    s<<"ID: "<<this->id_<<endl;
    s<<"Name: "<<this->name_<<endl;
    s<<"Type: "<<this->getType()<<endl;
    s<<"Condition: "<<condition<<endl;
    s<<"Criticality: "<<criticality<<endl;
    s<<"OS Version: "<<osVersion_<<endl;

    return s.str();

}
