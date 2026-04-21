//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_FORMATOINVALIDOEXCEPTION_H
#define PROYECTO01_FORMATOINVALIDOEXCEPTION_H

#include <stdexcept>
#include <string>
class InvalidFormat: public std::runtime_error {
    public:
    explicit InvalidFormat(const std::string& msg): std::runtime_error(std::string("Invalid format: ") + msg){}
};


#endif //PROYECTO01_FORMATOINVALIDOEXCEPTION_H