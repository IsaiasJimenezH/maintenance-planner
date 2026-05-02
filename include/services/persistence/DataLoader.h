//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_DATALOADER_H
#define PROYECTO01_DATALOADER_H
#include<stdexcept>
#include <vector>
#include <string>
#include <fstream>
#include <memory>

#include "../../exceptions/InvalidFormat.h"
#include"domain/equipment/Equipment.h"
#include"domain/incident/Incident.h"
#include"exceptions/InconsistentOperation.h"
#include<sstream>



class DataLoader {
private:
    static Severity parseSeverity(const std::string& severity);
    static Equipment* findEquipmentById(const std::vector<Equipment*>& equipments,
                                        const std::string& id);
    public:
    static std::unique_ptr<Equipment> createEquipment(
                    const std::string& id,
                    const std::string& name,
                    double condition,
                    double criticality,
                    const std::string& type,
                    const std::string& extraField

);
    static std::vector<std::unique_ptr<Equipment>> loadEquipmentsFromFile(const std::string& fileName);

static std::vector<std::unique_ptr<Incident>> loadIncidentsFromFile(
        const std::string& fileName,
        std::vector<Equipment*>& equipments
    );

};

//metodo en equipment agregar incidencia
#endif //PROYECTO01_DATALOADER_H