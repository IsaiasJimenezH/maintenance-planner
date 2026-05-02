//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_INCIDENT_H
#define PROYECTO01_INCIDENT_H

#include <string>
#include"domain/incident/Severity.h"

class Equipment;

class Incident {
private:
    std::string id;
    std::string description;
    Severity severity;
    int appearanceDay;
    bool active;
    Equipment* equipment;

    public:
    Incident(std::string id, std::string description, Severity severity, int appearanceDay, Equipment* equipment = nullptr);
    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getDescription() const;
    [[nodiscard]] Severity getSeverity() const;
    [[nodiscard]] int getAppearanceDay() const;
    [[nodiscard]] bool isActive() const;
    [[nodiscard]] Equipment* getEquipment() const;

    [[nodiscard]] std::string toStringIncident() const;

    void setActive(bool isActive);
    void setEquipment(Equipment* equipment);


};


#endif //PROYECTO01_INCIDENT_H