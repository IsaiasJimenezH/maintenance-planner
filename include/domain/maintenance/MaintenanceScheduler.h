//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_MAINTENANCESCHEDULER_H
#define PROYECTO01_MAINTENANCESCHEDULER_H

#include "MaintenanceStrategy.h"
#include <memory>

class MaintenanceScheduler {
public:
    std::unique_ptr<MaintenanceStrategy> chooseStrategy(Equipment& equipment);
    void assignMaintenance(Equipment& equipment);
};


#endif //PROYECTO01_MAINTENANCESCHEDULER_H