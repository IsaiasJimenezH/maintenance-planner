//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_EQUIPMENTSORTER_H
#define PROYECTO01_EQUIPMENTSORTER_H

#include "domain/equipment/Equipment.h"
#include <vector>

class EquipmentSorter {
private:
    void quickSort(std::vector<Equipment*>& equipments, int low, int high);
    int partition(std::vector<Equipment*>& equipments, int low, int high);

public:
    void sortByPriority(std::vector<Equipment*>& equipments);


};
#endif //PROYECTO01_EQUIPMENTSORTER_H