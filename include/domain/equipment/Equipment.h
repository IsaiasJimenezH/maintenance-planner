//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_EQUIPMENT_H
#define PROYECTO01_EQUIPMENT_H
#include <string>
#include <vector>
#include<iostream>
class Incident;
class Equipment {
protected:
    std::string id_;
    std::string name_;
    double estado_;
    double criticidad;
    int incidenciasActivas;
    int tiempoInactivo;

    std::vector<Incident*>incidencias;

public:
    Equipment(std::string  id, std::string  name, double estado, double criticidad);
    virtual ~Equipment() = default;

    [[nodiscard]] virtual std::string getType() const = 0;
    virtual void specificCheck() = 0;
    virtual void degradar()=0;

    [[nodiscard]] double calcularPrioridad() const;
    void incrementarTiempoInactivo();

    void resetTiempoInactivo();
    void agregarIncident(Incident* incident);
    // void resolverIncident(); resolver en carpeta de maintenance, un Equipment no se da mantenimiento solo

    // --- Getters ---
    [[nodiscard]] std::string getId() const;
    [[nodiscard]] std::string getName() const;
    [[nodiscard]] double getEstado() const;
    [[nodiscard]] double getCriticidad() const;
    [[nodiscard]] int getIncidenciasActivas() const;
    [[nodiscard]] int getTiempoInactivo() const;

    [[nodiscard]] const std::vector<Incident*>& getIncidencias() const;


};


#endif //PROYECTO01_EQUIPMENT_H