//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/incident/Severity.h"

std::string severityToString(Severity s) {
    switch (s) {
        case Severity::BAJA:    return "BAJA";
        case Severity::MEDIA:   return "MEDIA";
        case Severity::ALTA:    return "ALTA";
        case Severity::CRITICA: return "CRITICA";
    }
}