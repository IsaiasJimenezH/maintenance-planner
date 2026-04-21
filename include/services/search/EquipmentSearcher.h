//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_EQUIPMENTSEARCHER_H
#define PROYECTO01_EQUIPMENTSEARCHER_H

#include "domain/equipment/Equipment.h"
#include <string>
#include <vector>

class EquipmentSearcher {
public:
    Equipment* binarySearchById(const std::vector<Equipment*>& equipments, const std::string& id) const;

};

#endif //PROYECTO01_EQUIPMENTSEARCHER_H