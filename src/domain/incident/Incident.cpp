//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include <utility>
#include<sstream>
#include "../../../include/domain/incident/Incident.h"
#include "../../../include/domain/equipment/Equipment.h"

Incident::Incident(std::string id, std::string description, const Severity severity, const int appearanceDay, Equipment* equipment) :
    id(std::move(id)),
    description(std::move(description)),
    severity(severity),
    appearanceDay(appearanceDay),
    active(false),
    equipment(equipment)
{}

std::string Incident::getId() const {
    return id;
}

std::string Incident::getDescription() const {
    return description;
}

Severity Incident::getSeverity() const {
    return severity;
}

int Incident::getAppearanceDay() const {
    return appearanceDay;
}

bool Incident::isActive() const {
    return active;
}

Equipment* Incident::getEquipment() const {
    return equipment;
}

std::string Incident::toStringIncident() const {
    std::stringstream s;
    s << "Incident: " << id << std::endl;
    s << "Description: " << description << std::endl;
    s << "Severity: " << severityToString(severity) << std::endl;
    s << "Occurrence Day: " << appearanceDay << std::endl;

    if (equipment != nullptr) {
        s << "Equipment ID: " << equipment->getId() << std::endl;
    } else {
        s << "Equipment ID: NOT ASSIGNED" << std::endl;
    }

    if (active)
        s << "Status: ACTIVE" << std::endl;
    else
        s << "Status: RESOLVED" << std::endl;

    return s.str();


}

void Incident::setActive(bool isActive) {
    this->active = isActive;
}

void Incident::setEquipment(Equipment* equipment) {
    this->equipment = equipment;
}
