//
// Created by Isaías Jiménez Herrera on 15/4/26.
//

#include "../../../include/domain/incident/Severity.h"

std::string severityToString(Severity s) {
    switch (s) {
        case Severity::LOW:    return "LOW";
        case Severity::MEDIUM:   return "MEDIUM";
        case Severity::HIGH:    return "HIGH";
        case Severity::CRITICAL: return "CRITICAL";
    }
    return "UNKNOWN";

}
