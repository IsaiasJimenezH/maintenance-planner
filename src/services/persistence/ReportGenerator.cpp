//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/persistence/ReportGenerator.h"

#include "domain/equipment/Equipment.h"

ReportGenerator:: ReportGenerator(const std::string& filename) : reportFileName(filename) {}

void ReportGenerator:: generateDailyReport(int day, const std::vector<Equipment*>& attended, int backlog, const std::string& riskLevel) {
    std::ofstream file(reportFileName, std::ios::app);
    if (file.is_open()) {
        file<<"================================"<<std::endl;
        file << "-------- DAY " << day << " --------\n";
        file<<"================================"<<std::endl;
        file<<"Top Priority:"<<std::endl;
        for (Equipment* equipment : attended) {
            file<<equipment->getId()<<" ("<<equipment->calculatePriority()<<")."<<std::endl;
        }

        file<<std::endl;
        file << "Maintained Equipments:\n";
        for (auto* eq : attended) {//???
            file<<"ID: "<<eq->getId()<<std::endl;

        }
        file<<std::endl;
        file<<"Maintained Equipment Details."<<std::endl;
        for (auto* eq : attended) {
            file<<eq->getAllInfo()<<std::endl;
        }


        file << "Backlog pendiente: " << backlog << "\n";
        file << "Riesgo global: " << riskLevel << "\n\n";

    }
    file.close();
}