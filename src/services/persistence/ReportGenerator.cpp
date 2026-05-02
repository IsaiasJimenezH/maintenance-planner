//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/persistence/ReportGenerator.h"

#include "domain/equipment/Equipment.h"
#include "exceptions/InvalidFile.h"

ReportGenerator:: ReportGenerator(const std::string& filename) : reportFileName(filename) {}

void ReportGenerator:: generateDailyReport(
    int day,
    const std::vector<Equipment*>& attended,
    const std::vector<Equipment*>& pending,
    int backlog,
    const std::string& riskLevel
    ) {

    std::ofstream file(reportFileName, std::ios::app);
    if (!file.is_open()) {
        throw InvalidFile("Could not open report file: " + reportFileName);
    }
    file<<"================================"<<std::endl;
    file << "-------- DAY " << day << " --------\n";
    file<<"================================"<<std::endl;

    file<<"Top Priority:"<<std::endl;
    for (Equipment* equipment : attended) {
        file<<equipment->getId() << " ("<<equipment->calculatePriority()<< ")." << std::endl;
    }

    file<<std::endl;
    file << "Maintained Equipments:\n";
    for (auto* eq : attended) {
        file<<"ID: "<<eq->getId()<<std::endl;
    }

    file<<std::endl;
    file<<"Maintained Equipment Details: "<<std::endl;
    for (auto* eq : attended) {
        file<<eq->getAllInfo()<<std::endl;
    }

    file << "Pending summary: " << std::endl;
    file << "Pending equipments count: " << pending.size() << std::endl;
    file << "Top pending equipments: " << std::endl;

    int limit = std::min(5, static_cast<int>(pending.size()));
    for (int i = 0; i < limit; ++i) {
        file << pending[i]->getId()
             << " (" << pending[i]->calculatePriority() << ")." << std::endl;
    }

    file <<std::endl;
    file << "Backlog pending: " << backlog << "\n";
    file << "Global risk: " << riskLevel << "\n\n";



    file << "Simulation status: ";

    if (riskLevel == "CRITICAL") {
        file << "Laboratory in critical condition. " << std::endl;
    } else if (riskLevel == "HIGH") {
        file << "Laboratory under high operational risk. " << std::endl;
    } else if (riskLevel == "MEDIUM") {
        file << "Laboratory in moderate condition. " << std::endl;
    } else {
        file << "Laboratory operating under controlled conditions." << std::endl;
    }

    file << std::endl;
    file.close();
}