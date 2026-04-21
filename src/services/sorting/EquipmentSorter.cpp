//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/sorting/EquipmentSorter.h"

void EquipmentSorter::sortByPriority(std::vector<Equipment*>& equipments) {
    if (!equipments.empty()) {
        quickSort(equipments, 0, static_cast<int>(equipments.size()) - 1);
    }
}

void EquipmentSorter::quickSort(std::vector<Equipment*>& equipments, int low, int high) {
    if (low < high) {
        int pivotIndex = partition(equipments, low, high);
        quickSort(equipments, low, pivotIndex - 1);
        quickSort(equipments, pivotIndex + 1, high);
    }
}

int EquipmentSorter::partition(std::vector<Equipment*>& equipments, int low, int high) {
    double pivot = equipments[high]->calculatePriority();
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (equipments[j]->calculatePriority() > pivot) {
            i++;
            std::swap(equipments[i], equipments[j]);
        }
    }

    std::swap(equipments[i + 1], equipments[high]);
    return i + 1;
}
