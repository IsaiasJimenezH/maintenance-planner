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

    FileLogger(const string& filename);

    virtual ~FileLogger() = default;
   
    void log(const string& message) override; 

};


#endif //PROYECTO01_FILELOGGER_H