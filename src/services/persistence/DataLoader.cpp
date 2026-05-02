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
    if (sev=="CRITICAL") return Severity::CRITICAL;
    throw InvalidFormat("Unknown severity string" + sev);
}



Equipment* DataLoader::findEquipmentById(const std::vector<Equipment*>& equipments,
                                         const std::string& id) {
    for (Equipment* equipment : equipments) {
        if (equipment != nullptr && equipment->getId() == id) {
            return equipment;
        }
    }
    return nullptr;
}

std::unique_ptr<Equipment> DataLoader::createEquipment(
            const std::string& id,
            const std::string& name,
            double condition,
            double criticality,
            const std::string& type,
            const std::string& extraField
) {

    if (type == "Computer Equipment") {
        return std::make_unique<ComputerEquipment>(id, name, condition, criticality, extraField);
    }
    if (type == "Laboratory Equipment") {
        return std::make_unique<LaboratoryEquipment>(id, name, condition, criticality, extraField);
    }
    throw InconsistentOperation("Unknown Equipment type: " + type);

}


std::vector<std::unique_ptr<Equipment>> DataLoader::loadEquipmentsFromFile(const std::string& fileName) {
    std::ifstream file(fileName);

    if (!file.is_open()) {
        throw InvalidFile("File couldn't be opened: " + fileName);
    }

    std::vector<std::unique_ptr<Equipment>> equipments;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty() || line[0] == '#') {
            continue;
        }

        try {
            std::stringstream ss(line);
            std::string id, name, conditionStr, criticalityStr, type, extraField;

            if (!std::getline(ss, id, ';') ||
                !std::getline(ss, name, ';') ||
                !std::getline(ss, conditionStr, ';') ||
                !std::getline(ss, criticalityStr, ';') ||
                !std::getline(ss, type, ';') ||
                !std::getline(ss, extraField)) {
                throw InvalidFormat("Invalid equipment format at line " + std::to_string(lineNumber));
            }

            double condition = std::stod(conditionStr);
            double criticality = std::stod(criticalityStr);

            if (id.empty() || name.empty() || type.empty()) {
                throw InvalidFormat("Empty fields in equipment line " + std::to_string(lineNumber));
            }

            equipments.push_back(createEquipment(id, name, condition, criticality, type, extraField)
            );

        } catch (const InvalidFormat& e) {
            std::cerr << "Equipment ignored at line " << lineNumber << ": " << e.what() << '\n';

        } catch (const std::invalid_argument&) {
            std::cerr << "Numeric error in equipment line " << lineNumber << '\n';

        } catch (const std::out_of_range&) {
            std::cerr << "Out of range numeric value in equipment line " << lineNumber << '\n';
        }
    }
    file.close();
    return equipments;

}

std::vector<std::unique_ptr<Incident>> DataLoader::loadIncidentsFromFile(
    const std::string& fileName,
    std::vector<Equipment*>& equipments) {

    std::ifstream file(fileName);

    if (!file.is_open()) {
        throw InvalidFile("File couldn't be opened: " + fileName);
    }

    std::vector<std::unique_ptr<Incident>> incidents;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.empty() || line[0] == '#') {
            continue;
        }

        try {
            std::stringstream ss(line);
            std::string incidentId;
            std::string equipmentId;
            std::string description;
            std::string severityStr;
            std::string dayStr;

            if (!std::getline(ss, incidentId, ';') ||
                !std::getline(ss, equipmentId, ';') ||
                !std::getline(ss, description, ';') ||
                !std::getline(ss, severityStr, ';') ||
                !std::getline(ss, dayStr)) {
                throw InvalidFormat("Invalid incident format at line " + std::to_string(lineNumber));
            }

            if (incidentId.empty() || equipmentId.empty() || description.empty()) {
                throw InvalidFormat("Empty fields in incident line " + std::to_string(lineNumber));
            }

            int appearanceDay = std::stoi(dayStr);
            Severity severity = parseSeverity(severityStr);

            Equipment* equipment = findEquipmentById(equipments, equipmentId);
            if (equipment == nullptr) {
                throw InconsistentOperation(
                    "Incident " + incidentId + " references unknown equipment " + equipmentId
                );
            }

            auto incident = std::make_unique<Incident>(
                incidentId,
                description,
                severity,
                appearanceDay,
                equipment
            );

            incidents.push_back(std::move(incident));

        } catch (const InvalidFormat& e) {
            std::cerr << "Incident ignored at line " << lineNumber << ": " << e.what() << '\n';
        } catch (const InconsistentOperation& e) {
            std::cerr << "Incident ignored at line " << lineNumber << ": " << e.what() << '\n';
        } catch (const std::invalid_argument&) {
            std::cerr << "Numeric error in incident line " << lineNumber << '\n';
        } catch (const std::out_of_range&) {
            std::cerr << "Out of range numeric value in incident line " << lineNumber << '\n';
        }
    }

    file.close();
    return incidents;
}