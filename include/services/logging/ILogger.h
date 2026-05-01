//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_ILOGGER_H
#define PROYECTO01_ILOGGER_H
#pragma once
#include <string>
using namespace std;
#include <iostream>


class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& message) = 0;
    virtual void show()=0;
};



#endif //PROYECTO01_ILOGGER_H