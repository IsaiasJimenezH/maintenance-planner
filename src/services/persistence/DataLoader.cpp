//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/services/persistence/DataLoader.h"

void DataLoader ::load(const std::string& filename, std::vector<Equipment*>& equipmentList){
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw InvalidFile("Error crítico: Archivo de entrada no encontrado o inválido.");
    }

    std::string line;
    while (std::getline(file, line)) {
        // Aquí iría la lógica de parseo separando por ';' 
        // y creando objetos Equipment o Incidents.
        // Ejemplo: si detecta "EQ-", instancia un equipo y lo hace push_back.
    }
    file.close();
}
}