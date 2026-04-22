//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/search/EquipmentSearcher.h"

// equipments must be sorted by id in ascending order.
Equipment* EquipmentSearcher::binarySearchById(const std::vector<Equipment*>& equipments, const std::string& id) const {

    int left = 0;
    int right = static_cast<int>(equipments.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        const std::string currentId = equipments[mid]->getId();

        if (currentId == id) {
            return equipments[mid];
        }
        if (currentId < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return nullptr;

}