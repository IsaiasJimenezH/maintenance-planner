//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_EMERGENCYMAINTENANCE_H
#define PROYECTO01_EMERGENCYMAINTENANCE_H
#include "MaintenanceStrategy.h"

class EmergencyMaintenance : public MaintenanceStrategy {
    public:
    ~EmergencyMaintenance() override = default;

    void execute(Equipment& equipment) override;
    std::string name() const override;
};


#endif //PROYECTO01_EMERGENCYMAINTENANCE_H