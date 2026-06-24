#pragma once
#include <string>

class Bill {
public:
    int id;
    int patientId;
    double consultation;
    double medicine;
    double lab;
    Bill(int id_, int patientId_, double consultation_, double medicine_, double lab_);
    ~Bill();
    double total() const;
    Bill operator+(const Bill& other) const;
    bool operator>(const Bill& other) const;
};
