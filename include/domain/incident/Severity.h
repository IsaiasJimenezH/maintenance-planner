//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_SEVERITY_H
#define PROYECTO01_SEVERITY_H
#include <string>


enum class Severity {
      LOW,
      MEDIUM,
      HIGH,
      CRITICAL
};
std::string severityToString(Severity severity);


#endif //PROYECTO01_SEVERITY_H