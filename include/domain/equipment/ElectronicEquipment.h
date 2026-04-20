//
// Created by isaac on 19/04/2026.
//

#ifndef PROYECTO01_ELECTRONICEQUIPMENT_H
#define PROYECTO01_ELECTRONICEQUIPMENT_H


#include"domain/equipment/Equipment.h"
class ElectronicEquipment :public Equipment{
    private:
    std::string powerStatus;
    public:

    ElectronicEquipment(const std::string& id, const std::string& name, double estado, const std::string& powerStatus);
    std:: string getType() const override;
    void specificCheck() override;
    void applyMaintenanceEffect() override;
    void regulatePowerStatus() ;

};



#endif //PROYECTO01_ELECTRONICEQUIPMENT_H
