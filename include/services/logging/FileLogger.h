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
    std::ofstream logFile;
    std::string filename;
public:
    explicit FileLogger(const std::string& filename);


   
    void log(const std::string& message) override;
    void show() override;
    std::string getFileName();

};


#endif //PROYECTO01_FILELOGGER_H