cmake_minimum_required(VERSION 3.16)
project(SmartHospitalManagementSystem)
set(CMAKE_CXX_STANDARD 17)
option(USE_QT "Build with Qt GUI (requires Qt6)" OFF)

if(USE_QT)
    find_package(Qt6 COMPONENTS Widgets Charts REQUIRED)
    add_executable(hospital_app
        src/main.cpp
        src/MainWindow.cpp
        src/LoginDialog.cpp
        src/impl/Patient.cpp
        src/impl/Doctor.cpp
        src/impl/Appointment.cpp
        src/impl/Bill.cpp
        src/impl/HospitalSystem.cpp
        src/MainWindow.h
        src/LoginDialog.h
        src/include/Person.h
        src/include/Patient.h
        src/include/Doctor.h
        src/include/Appointment.h
        src/include/Bill.h
        src/include/HospitalSystem.h
    )
    target_include_directories(hospital_app PRIVATE src src/include src/impl)
    target_link_libraries(hospital_app PRIVATE Qt6::Widgets Qt6::Charts)
else()
    add_executable(hospital_console
        src/console_main.cpp
        src/impl/Patient.cpp
        src/impl/Doctor.cpp
        src/impl/Appointment.cpp
        src/impl/Bill.cpp
        src/impl/HospitalSystem.cpp
        src/include/Person.h
        src/include/Patient.h
        src/include/Doctor.h
        src/include/Appointment.h
        src/include/Bill.h
        src/include/HospitalSystem.h
    )
    target_include_directories(hospital_console PRIVATE src src/include src/impl)
endif()
