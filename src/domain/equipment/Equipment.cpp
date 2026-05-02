//
// Created by isaac on 19/04/2026.
//

#include <utility>

#include "domain/equipment/Equipment.h"
#include "domain/incident/Incident.h"

Equipment::Equipment(std::string id, std::string name, const double condition, double criticality) : id_(std::move(id)),
    name_(std::move(name)),
    condition(condition),
    criticality(criticality),
    activeIncidents(0),
    inactiveTime(0) {
}

double Equipment::calculatePriority() const {
    return (criticality * 0.5) +
           (activeIncidents * 0.3) +
           (inactiveTime * 0.2);
}

void Equipment::increaseInactiveTime() {
    inactiveTime++;
}

void Equipment::resetInactiveTime() {
    inactiveTime = 0;
}

void Equipment::addIncident(Incident *incident) {
    if (incident != nullptr) {

        for (Incident* existing : incidents) {
            if (existing == incident) {
                return;
            }
        }

        incidents.push_back(incident);
        if (incident->isActive()) {
            activeIncidents++;
        }
    }
}

void Equipment::resolveOneIncidentAfterMaintenance() {
    for (Incident *incident: incidents) {
        if (incident != nullptr && incident->isActive()) {
            incident->setActive(false);
            if (activeIncidents > 0) {
                activeIncidents--;
            }
            return;
        }
    }
}

void Equipment::resolveAllIncidentsAfterMaintenance() {
    for (Incident *incident: incidents) {
        if (incident != nullptr && incident->isActive()) {
            incident->setActive(false);
        }
    }
    activeIncidents = 0;
}

std::string Equipment::getId() const {
    return id_;
}

std::string Equipment::getName() const {
    return name_;
}

double Equipment::getCondition() const {
    return condition;
}

double Equipment::getCriticality() const {
    return criticality;
}

int Equipment::getActiveIncidents() const {
    return activeIncidents;
}

int Equipment::getInactiveTime() const {
    return inactiveTime;
}


const std::vector<Incident *> &Equipment::getIncidents() const {
    return incidents;
}
