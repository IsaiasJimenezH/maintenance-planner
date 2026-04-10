cmake_minimum_required(VERSION 4.1)
project(Proyecto01)

set(CMAKE_CXX_STANDARD 14)

add_executable(Proyecto01
        main.cpp
        src/app/Application.cpp
        include/app/Application.h
        include/domain/Equipment.h
        src/domain/Microscope.cpp
        include/domain/Microscope.h
        src/domain/Centrifuge.cpp
        include/domain/Centrifuge.h
        src/domain/Incident.cpp
        include/domain/Incident.h
        include/log/ILogger.h
        src/log/FileLogger.cpp
        include/log/FileLogger.h
        src/log/ReportGenerator.cpp
        include/log/ReportGenerator.h
        include/exceptions/ProjectException.h
)
