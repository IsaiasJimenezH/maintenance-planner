//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include <utility>

#include "../../../include/domain/incident/Incident.h"

Incident::Incident(std::string id, std::string descripcion, const Severity severity, const int diaAparicion) : id(std::move(id)),descripcion(std::move(descripcion)),severity(severity),
diaAparicion(diaAparicion),
activa(true)
{
}

std::string Incident::getId() const {
    return id;
}

std::string Incident::getDescripcion() const {
    return descripcion;
}

Severity Incident::getSeveridad() const {
    return severity;
}

int Incident::getDiaAparicion() const {
    return diaAparicion;
}

bool Incident::isActiva() const {
    return activa;
}

string Incident::toStringIncident() const {
    stringstream s;
    s<<"Incident :"<<id<<endl;
    s<<"Descripcion:"<<descripcion<<endl;
    s<<"Severidad:"<<severityToString(severity)<<endl;
    s<<"Dia Aparicion:"<<diaAparicion<<endl;
    if (activa)
        s<<"Estado: ACTIVA"<<endl;
    else
        s<<"Estado: RESUELTA"<<endl;

    return s.str();


}

void Incident::setActiva(bool isActiva) {
    this->activa = isActiva;
}
