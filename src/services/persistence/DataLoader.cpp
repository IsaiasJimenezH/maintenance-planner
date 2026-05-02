//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/persistence/DataLoader.h"
#include<iostream>
#include "domain/equipment/ComputerEquipment.h"
#include "domain/equipment/LaboratoryEquipment.h"
#include "exceptions/InvalidFile.h"
using namespace std;

Severity DataLoader::parseSeverity(const std::string& sev) {
    if (sev=="LOW") return Severity::LOW;
    if (sev=="MEDIUM") return Severity::MEDIUM;
    if (sev=="HIGH") return Severity::HIGH;
    if (sev=="VERY_HIGH") return Severity::CRITICAL;
    throw InvalidFormat("Unknown severity string");
}

std::unique_ptr<Equipment>  DataLoader::createEquipment(const string &id, const string &name, const double condition,
    const double criticality, const string &type, stringstream &ss) {
    if (type=="Computer Equipment") {
        string osVersion;
        ss >> std::ws;
       getline(ss, osVersion);
        return std::make_unique<ComputerEquipment>(id, name, condition, criticality, osVersion);
    }
    if (type=="Laboratory Equipment") {
         string calibrationDate;
        ss >> std::ws;
        getline(ss, calibrationDate);
        return std::make_unique<LaboratoryEquipment>(id, name, condition, criticality,calibrationDate);
    }
    throw InconsistentOperation("Unknown Equipment type");
}

std::vector<std::unique_ptr<Equipment> > DataLoader::loadEquipmentsFromFile(const std::string &fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        throw InvalidFile("File couldnt be opened");
    }
    std::vector<std::unique_ptr<Equipment>> equipments;
    std::string line;
    int lineNumber = 0;
    while (std::getline(file,line)) {
        lineNumber++;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#') continue;
        if (line.find("INC") == 0)  continue;
        try {
            std::stringstream ss(line);
            std::string id,name,type;
            double condition,criticality;
            char separator=';';

            std::getline(ss,type,separator);
            std::getline(ss,name, separator);
            ss>>condition>>separator>>criticality>>separator;
            std::getline(ss, type, ';');

            if (id.empty() || name.empty() || type.empty()) {
                throw InvalidFormat("Empty spaces in line " +
                                    std::to_string(lineNumber));
            }

            equipments.push_back(createEquipment(id,name,condition,criticality,type,ss));


        }catch (const InvalidFormat& e) {
            std::cerr << "Equipo ignorado linea " << lineNumber<< ": " << e.what() << "\n";

        } catch (const std::invalid_argument&) {
            std::cerr << "Error numerico en linea " << lineNumber << "\n";



        }

        file.close();


    }
    return equipments;
}
