#include "../include/Appointment.h"
#include <iostream>

Appointment::Appointment(int id_, int patientId_, int doctorId_, const std::string& dateTime_, const std::string& status_)
: id(id_), patientId(patientId_), doctorId(doctorId_), dateTime(dateTime_), status(status_){
    std::cout << "[Ctor] Appointment created: " << id << " (P:" << patientId << " D:" << doctorId << ")\n";
}

Appointment::~Appointment(){
    std::cout << "[Dtor] Appointment removed: " << id << "\n";
}
