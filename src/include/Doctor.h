#pragma once
#include "Person.h"
#include <string>

class Doctor : public Person {
public:
    std::string specialization;
    int experience;
    std::string availability;
    Doctor(int id_, const std::string& name_, int age_, const std::string& gender_, const std::string& contact_, const std::string& specialization_, int experience_, const std::string& availability_);
    void displayDetails() override;
    ~Doctor();
};
