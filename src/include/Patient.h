#pragma once
#include "Person.h"
#include <string>

class Patient : public Person {
public:
    std::string disease;
    int assignedDoctorId;
    Patient(int id_, const std::string& name_, int age_, const std::string& gender_, const std::string& contact_, const std::string& disease_, int assignedDoctorId_);
    void displayDetails() override;
    ~Patient();
};
