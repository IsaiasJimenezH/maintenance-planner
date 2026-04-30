//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_FILELOGGER_H
#define PROYECTO01_FILELOGGER_H
#pragma once
#include "ILogger.h"
#include <fstream>
#include <stdexcept>

class FileLogger : public ILogger {
private:

    ofstream logFile;
public:

    FileLogger(const string& filename) {
        logFile.open(filename, std::ios::app);
        if (!logFile.is_open()) {
            throw runtime_error("NO SE PUDO ABRIR EL ARCHIVO. error");
        }
    }

    ~FileLogger() {
        if (logFile.is_open()) logFile.close();
    }

    void log(const string& message) override {
        if (logFile.is_open()) {
            logFile << message << "\n";
        }
    }
};


#endif //PROYECTO01_FILELOGGER_H