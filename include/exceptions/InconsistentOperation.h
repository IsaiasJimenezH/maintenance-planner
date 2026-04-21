//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_OPERACIONINCONSISTENTEEXCEPTION_H
#define PROYECTO01_OPERACIONINCONSISTENTEEXCEPTION_H

#include <string>
#include<stdexcept>
class InconsistentOperation :public std::runtime_error {
    public:
    explicit InconsistentOperation(const std::string& msg): std::runtime_error(std::string("Inconsistent operation: ") + msg){}
};


#endif //PROYECTO01_OPERACIONINCONSISTENTEEXCEPTION_H