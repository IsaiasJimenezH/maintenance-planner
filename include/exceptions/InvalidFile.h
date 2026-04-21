//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_ARCHIVOINVALIDOEXCEPTION_H
#define PROYECTO01_ARCHIVOINVALIDOEXCEPTION_H

#include<stdexcept>
#include <string>

class InvalidFile: public std::runtime_error {
    public:
    explicit InvalidFile(const std::string& file): std::runtime_error(std::string("Invalid file: ") + file){}
};


#endif //PROYECTO01_ARCHIVOINVALIDOEXCEPTION_H