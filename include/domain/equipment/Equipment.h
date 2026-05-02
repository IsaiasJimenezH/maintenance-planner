//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_EQUIPMENT_H
#define PROYECTO01_EQUIPMENT_H
#include <string>
#include <vector>

class Incident;

class Equipment {
protected:
    std::string id_;
    std::string name_;
    double condition;
    double criticality;
    int activeIncidents;
    int inactiveTime;

    std::vector<Incident*>incidents;

public:
    Equipment(std::string  id, std::string  name, double condition, double criticality);
    virtual ~Equipment() = default;

    [[nodiscard]] virtual std::string getType() const = 0;
    virtual void specificCheck() = 0;
    virtual void deteriorate()=0;
    virtual void performMaintenance() = 0;
virtual std::string getAllInfo()=0;
    [[nodiscard]] double calculatePriority() const;
    void increaseInactiveTime();

    void resetInactiveTime();
    void addIncident(Incident* incident);
    // void resolverIncident(); resolver en carpeta de maintenance, un Equipment no se da mantenimiento solo

    void resolveOneIncidentAfterMaintenance(); // No repara solo: solo refleja una incidencia resuelta tras mantenimiento
    void resolveAllIncidentsAfterMaintenance(); // No repara solo: solo refleja incidencias resueltas tras mantenimiento

    // --- Getters ---
    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getName() const;
    [[nodiscard]] double getCondition() const;
    [[nodiscard]] double getCriticality() const;
    [[nodiscard]] int getActiveIncidents() const;
    [[nodiscard]] int getInactiveTime() const;

    [[nodiscard]] const std::vector<Incident*>& getIncidents() const;


};


#endif //PROYECTO01_EQUIPMENT_H