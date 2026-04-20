cmake_minimum_required(VERSION 3.28)
project(Proyecto01)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(Proyecto01
        main.cpp

        src/app/MaintenancePlannerSystem.cpp

        src/domain/equipment/ComputerEquipment.cpp
        src/domain/equipment/LaboratoryEquipment.cpp

        src/domain/incident/Incident.cpp
        src/domain/incident/Severity.cpp

        src/domain/maintenance/MaintenanceScheduler.cpp
        src/domain/maintenance/PreventiveMaintenance.cpp
        src/domain/maintenance/CorrectiveMaintenance.cpp
        src/domain/maintenance/EmergencyMaintenance.cpp

        src/exceptions/InvalidFile.cpp
        src/exceptions/InvalidFormat.cpp
        src/exceptions/InconsistentOperation.cpp

        src/services/logging/FileLogger.cpp

        src/services/persistence/DataLoader.cpp
        src/services/persistence/ReportGenerator.cpp

        src/services/search/EquipmentSearcher.cpp
        src/services/sorting/EquipmentSorter.cpp
        src/app/MaintenancePlannerSystem.cpp
        include/domain/equipment/Equipment.h
        src/domain/equipment/ElectronicEquipment.cpp
        include/domain/equipment/ElectronicEquipment.h
        src/domain/equipment/Equipment.cpp
)