//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include "../../../include/services/logging/FileLogger.h"

FileLogger::FileLogger(const string& filename) {
    logFile.open(filename, std::ios::app);
    if (!logFile.is_open()) {
        throw runtime_error("NO SE PUDO ABRIR EL ARCHIVO. error");
    }
}

FileLogger::~FileLogger() {
    if (logFile.is_open()) logFile.close();
}

void FileLogger:: log(const string& message) {
    if (logFile.is_open()) {
        logFile << message << "\n";
    }
}