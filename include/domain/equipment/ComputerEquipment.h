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
    ComputerEquipment(const std::string& id, const std::string& name, double condition,double criticality, const std::string& osVersion);

    ~ComputerEquipment() override = default;

    void performMaintenance() override;
    [[nodiscard]] std::string getType() const override;
    void specificCheck() override;

    void deteriorate() override;

    std::string getOsVersion()const;
    std::string getAllInfo() override;




};


#endif //PROYECTO01_COMPUTEREQUIPMENT_H