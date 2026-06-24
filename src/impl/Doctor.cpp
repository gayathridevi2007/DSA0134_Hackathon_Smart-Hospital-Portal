#include "../include/Doctor.h"
#include <iostream>

Doctor::Doctor(int id_, const std::string& name_, int age_, const std::string& gender_, const std::string& contact_, const std::string& specialization_, int experience_, const std::string& availability_)
: Person(id_, name_, age_, gender_, contact_), specialization(specialization_), experience(experience_), availability(availability_){
    std::cout << "[Ctor] Doctor created: " << id << " - " << name << "\n";
}

void Doctor::displayDetails(){
    std::cout << "Doctor[" << id << "] " << name << ", Spec:" << specialization << ", Exp:" << experience << "\n";
}

Doctor::~Doctor(){
    std::cout << "[Dtor] Doctor deleted: " << id << " - " << name << "\n";
}
