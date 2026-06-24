#include "../include/Patient.h"
#include <iostream>

Patient::Patient(int id_, const std::string& name_, int age_, const std::string& gender_, const std::string& contact_, const std::string& disease_, int assignedDoctorId_)
: Person(id_, name_, age_, gender_, contact_), disease(disease_), assignedDoctorId(assignedDoctorId_){
    std::cout << "[Ctor] Patient created: " << id << " - " << name << "\n";
}

void Patient::displayDetails(){
    std::cout << "Patient[" << id << "] " << name << ", Age:" << age << ", Disease:" << disease << "\n";
}

Patient::~Patient(){
    std::cout << "[Dtor] Patient deleted: " << id << " - " << name << "\n";
}
