//
// Created by isaac on 19/04/2026.
//

#include <utility>

#include "domain/equipment/Equipment.h"

Equipment::Equipment(std::string id, std::string name, const double estado, double criticidad):id_(std::move(id)), name_(std::move(name)), estado_(estado),
criticidad(criticidad),incidenciasActivas(0),tiempoInactivo(0)
 {}

double Equipment::calcularPrioridad() const {
 return ( criticidad * 0.5) +
( incidenciasActivas * 0.3) +
( tiempoInactivo * 0.2);
}

void Equipment::incrementarTiempoInactivo() {
 tiempoInactivo++;
}

void Equipment::agregarIncident(Incident *incident) {
 if (incident!=nullptr) {
  incidencias.push_back(incident);
 }
}

std::string Equipment::getId() const {
 return id_;
}

std::string Equipment::getName() const {
 return name_;
}

double Equipment::getEstado() const {
 return estado_;
}

double Equipment::getCriticidad() const {
 return criticidad;
}

int Equipment::getIncidenciasActivas() const {
 return incidenciasActivas;
}

int Equipment::getTiempoInactivo() const {
 return tiempoInactivo;
}


const std::vector<Incident *> & Equipment::getIncidencias() const {
 return incidencias;
}
