//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#include "../../../include/services/logging/FileLogger.h"
#include "exceptions/InvalidFile.h"
using namespace std;
FileLogger::FileLogger(const string& filename) {
   this->filename  = filename;
    logFile.open(filename, std::ios::app);
    if (!logFile.is_open()) {
        throw InvalidFile("File could not be opened.");
    }
}



void FileLogger:: log(const string& message) {
    if (logFile.is_open()) {
        logFile << message << "\n";
    }else {
        throw InvalidFile("File could not be opened for writing.");
    }

}

void FileLogger::show() {
    std::ifstream in(filename);
if (!in.is_open()) {
    throw InvalidFile("File could not be opened for reading.");
}else {
    std::string line;
    while (std::getline(in, line)) {
        std::cout << line << std::endl;

    }
}
in.close();
}

std::string FileLogger::getFileName() {
    return filename;
}
