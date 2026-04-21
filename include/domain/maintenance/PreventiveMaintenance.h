//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_PREVENTIVEMAINTENANCE_H
#define PROYECTO01_PREVENTIVEMAINTENANCE_H
#include "MaintenanceStrategy.h"

class PreventiveMaintenance : public MaintenanceStrategy {
public:
    ~PreventiveMaintenance() override = default;

    void execute(Equipment& equipment) override;
    std::string name() const override;
};


#endif //PROYECTO01_PREVENTIVEMAINTENANCE_H