//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/persistence/ReportGenerator.h"

#include "domain/equipment/Equipment.h"

ReportGenerator:: ReportGenerator(const std::string& filename) : reportFileName(filename) {}

void ReportGenerator:: generateDailyReport(int day, const std::vector<Equipment*>& attended, int backlog, const std::string& riskLevel) {
    std::ofstream file(reportFileName, std::ios::app);
    if (file.is_open()) {
        file << "--- Dia " << day << " ---\n";
        file << "Equipos atendidos hoy:\n";
        for (auto* eq : attended) {//???
            file<<"ID: "<<eq->getId()<<"\n";

        }
        file << "Backlog pendiente: " << backlog << "\n";
        file << "Riesgo global: " << riskLevel << "\n\n";

    }
    file.close();
}