//
// Created by Isaías Jiménez Herrera on 10/4/26.
//
#include<iostream>


#include"domain/equipment/ComputerEquipment.h"
#include "domain/equipment/LaboratoryEquipment.h"
#include "domain/incident/Incident.h"
using namespace std;


int main() {

   // --- Crear equipos ---
    ComputerEquipment pc("EQ-001", "PC Laboratorio A", 80.0, 7.0, "Ubuntu 22.04");
    LaboratoryEquipment sensor("EQ-002", "Sensor de temperatura", 65.0, 9.0, "2025-01-15");

    // --- Crear incidencias ---
    Incident inc1("INC-001", "Fallo en disco duro", Severity::ALTA, 1);
    Incident inc2("INC-002", "Sensor descalibrado", Severity::CRITICA, 1);

    // --- Asociar incidencias a los equipos ---
    pc.agregarIncident(&inc1);
    sensor.agregarIncident(&inc2);

    // --- Estado inicial ---
    std::cout << "=== ESTADO INICIAL ===" << std::endl;
    std::cout << pc.getType() << " [" << pc.getId() << "] "
              << "estado=" << pc.getEstado()
              << " prioridad=" << pc.calcularPrioridad() << std::endl;
     std::cout << "  Diagnostico: " <<endl;
         pc.specificCheck() ;
    std::cout << "  " << inc1.toStringIncident() << std::endl;

    std::cout << sensor.getType() << " [" << sensor.getId() << "] "
              << "estado=" << sensor.getEstado()
              << " prioridad=" << sensor.calcularPrioridad() << std::endl;
     std::cout << "  Diagnostico: " << std::endl;
     sensor.specificCheck() ;
    std::cout << "  " << inc2.toStringIncident() << std::endl;

    // --- Simular 3 dias de degradacion ---
    std::cout << "\n=== SIMULANDO 3 DIAS ===" << std::endl;
    for (int dia = 1; dia <= 3; dia++) {
        pc.degradar();
        pc.incrementarTiempoInactivo();
        sensor.degradar();
        sensor.incrementarTiempoInactivo();

        std::cout << "Dia " << dia << ":" << std::endl;
        std::cout << "  " << pc.getId()
                  << " estado=" << pc.getEstado()
                  << " prioridad=" << pc.calcularPrioridad()
                  << " tiempoInactivo=" << pc.getTiempoInactivo() << std::endl;
        std::cout << "  " << sensor.getId()
                  << " estado=" << sensor.getEstado()
                  << " prioridad=" << sensor.calcularPrioridad()
                  << " tiempoInactivo=" << sensor.getTiempoInactivo() << std::endl;
    }

    // --- Estado final ---
    std::cout << "\n=== ESTADO FINAL ===" << std::endl;
   pc.specificCheck();
     sensor.specificCheck() ;










    return 0;
}