//
// Created by Isaías Jiménez Herrera on 10/4/26.
//

#ifndef PROYECTO01_EQUIPMENT_H
#define PROYECTO01_EQUIPMENT_H
#include <string>

class Equipment {
protected:
    std::string id_;
    std::string name_;
    double estado_;

public:
    Equipment(const std::string& id, const std::string& name, double estado): id_(id), name_(name), estado_(estado) {}
    virtual ~Equipment() = default;

    virtual std::string getType() const = 0;
    virtual void specificCheck() = 0;
    virtual void applyMaintenanceEffect() = 0;

};


#endif //PROYECTO01_EQUIPMENT_H