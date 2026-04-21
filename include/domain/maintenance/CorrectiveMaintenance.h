//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_CORRECTIVEMAINTENANCE_H
#define PROYECTO01_CORRECTIVEMAINTENANCE_H

#include "MaintenanceStrategy.h"

class CorrectiveMaintenance : public MaintenanceStrategy {
public:
    ~CorrectiveMaintenance() override = default;

    void execute(Equipment& equipment) override;
    std::string name() const override;
};


#endif //PROYECTO01_CORRECTIVEMAINTENANCE_H