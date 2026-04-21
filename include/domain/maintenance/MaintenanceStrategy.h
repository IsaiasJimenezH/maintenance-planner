//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_MAINTENANCESTRATEGY_H
#define PROYECTO01_MAINTENANCESTRATEGY_H
#include "../equipment/Equipment.h"
#include <string>

class MaintenanceStrategy {
public:
    virtual ~MaintenanceStrategy() = default;

    virtual void execute(Equipment& equipment) = 0;
    virtual std::string name() const = 0;
};


#endif //PROYECTO01_MAINTENANCESTRATEGY_H