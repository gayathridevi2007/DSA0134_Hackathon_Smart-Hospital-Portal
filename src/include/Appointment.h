#pragma once
#include <string>

class Appointment {
public:
    int id;
    int patientId;
    int doctorId;
    std::string dateTime;
    std::string status;
    Appointment(int id_, int patientId_, int doctorId_, const std::string& dateTime_, const std::string& status_);
    ~Appointment();
};
