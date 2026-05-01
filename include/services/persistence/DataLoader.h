//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#ifndef PROYECTO01_DATALOADER_H
#define PROYECTO01_DATALOADER_H
#pragma once
#include <vector>
#include <string>
#include <fstream>
#include "../../exceptions/InvalidFile.h"
using namespace std; 


class Equipment; 

class DataLoader {
    public:
    static void load(const std::string& filename, std::vector<Equipment*>& equipmentList);

};

//metodo en equipment agregar incidencia
#endif //PROYECTO01_DATALOADER_H