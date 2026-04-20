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
    std::string descripcion;
    Severity severity;
    int diaAparicion;
    bool activa;
    public:
    Incident(std::string id, std::string descripcion, Severity severity, int diaAparicion);
    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getDescripcion() const;
    [[nodiscard]] Severity getSeveridad() const;
    [[nodiscard]] int getDiaAparicion() const;
    [[nodiscard]] bool isActiva() const;

    [[nodiscard]] string toStringIncident() const;

    void setActiva(bool isActiva);


};


#endif //PROYECTO01_INCIDENT_H