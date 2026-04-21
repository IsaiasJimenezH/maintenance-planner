//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_INCIDENT_H
#define PROYECTO01_INCIDENT_H

#include <string>
#include<sstream>
using namespace std;
#include"domain/incident/Severity.h"
class Incident {
private:
    std::string id;;
    std::string description;
    Severity severity;
    int appearanceDay;
    bool active;
    public:
    Incident(std::string id, std::string description, Severity severity, int appearanceDay);
    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getDescription() const;
    [[nodiscard]] Severity getSeverity() const;
    [[nodiscard]] int getAppearanceDay() const;
    [[nodiscard]] bool isActive() const;

    [[nodiscard]] string toStringIncident() const;

    void setActive(bool isActive);


};


#endif //PROYECTO01_INCIDENT_H