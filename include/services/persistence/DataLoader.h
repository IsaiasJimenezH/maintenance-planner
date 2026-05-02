//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_DATALOADER_H
#define PROYECTO01_DATALOADER_H
#pragma once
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

    static std::unique_ptr<Equipment> createEquipment(const std::string& id,const std::string& name,double condition,double criticality,const std::string& type,std::stringstream& ss);
    public:
    static std::vector<std::unique_ptr<Equipment>> loadEquipmentsFromFile(const std::string& filename);
    static std::vector<Equipment*> loadIncidentsFromFile(std::string fileName);
    void assignIncidentsToEquipment(std::vector<Equipment*>& equipment,std::vector<Incident*>& incidents);

};

//metodo en equipment agregar incidencia
#endif //PROYECTO01_DATALOADER_H