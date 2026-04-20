//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_LABORATORYEQUIPMENT_H
#define PROYECTO01_LABORATORYEQUIPMENT_H


#include "Equipment.h"
#include <string>

class LaboratoryEquipment : public Equipment {
private:
    std::string calibrationDate_;

public:
    LaboratoryEquipment(const std::string& id, const std::string& name, double estado,double criticidad, std::string  calibrationDate);

    ~LaboratoryEquipment() override = default;

    [[nodiscard]] std::string getType() const override;
    void specificCheck() override;
    void degradar() override;

[[nodiscard]] std::string getCalibrationDate() const;
    void calibrateSensor();
};


#endif //PROYECTO01_LABORATORYEQUIPMENT_H