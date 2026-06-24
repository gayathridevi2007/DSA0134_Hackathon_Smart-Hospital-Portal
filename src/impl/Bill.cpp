#include "../include/Bill.h"
#include <iostream>

Bill::Bill(int id_, int patientId_, double consultation_, double medicine_, double lab_)
: id(id_), patientId(patientId_), consultation(consultation_), medicine(medicine_), lab(lab_){
    std::cout << "[Ctor] Bill created: " << id << " for Patient " << patientId << "\n";
}

double Bill::total() const { return consultation + medicine + lab; }

Bill Bill::operator+(const Bill& other) const {
    Bill sum(-1, patientId, consultation + other.consultation, medicine + other.medicine, lab + other.lab);
    return sum;
}

bool Bill::operator>(const Bill& other) const {
    return total() > other.total();
}

Bill::~Bill(){
    std::cout << "[Dtor] Bill removed: " << id << "\n";
}
