//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_COMPUTEREQUIPMENT_H
#define PROYECTO01_COMPUTEREQUIPMENT_H
#include "Equipment.h"



class ComputerEquipment : public Equipment {
private:
    std::string osVersion_;

public:
    ComputerEquipment(const std::string& id, const std::string& name, double estado, const std::string& osVersion);

    ~ComputerEquipment() override = default;

    std::string getType() const override;
    void specificCheck() override;
    void applyMaintenanceEffect() override;

    void runDiagnostics();
};


#endif //PROYECTO01_COMPUTEREQUIPMENT_H