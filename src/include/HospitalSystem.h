#pragma once
#include <vector>
#include <string>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"

class HospitalSystem {
public:
    std::vector<Patient*> patients;
    std::vector<Doctor*> doctors;
    std::vector<Appointment> appointments;
    std::vector<Bill> bills;

    HospitalSystem();
    ~HospitalSystem();

    // Patient methods
    void addPatient(Patient* p);
    std::vector<Patient*> searchPatientsByName(const std::string& name) const;
    Patient* searchPatient(int id);
    Patient* searchPatient(const std::string& name);
    bool updatePatient(int id, const Patient& updated);
    bool deletePatient(int id);

    // Doctor methods
    void addDoctor(Doctor* d);
    void addDoctor(int id, const std::string& name, int age, const std::string& gender,
                   const std::string& contact, const std::string& specialization,
                   int experience, const std::string& availability);
    Doctor* searchDoctor(int id);
    Doctor* searchDoctor(const std::string& name);
    std::vector<Doctor*> searchDoctorsBySpecialization(const std::string& specialization) const;
    Doctor* recommendDoctor(const std::string& disease) const;
    bool updateDoctor(int id, const Doctor& updated);
    bool deleteDoctor(int id);

    // Appointments
    void addAppointment(const Appointment& a);
    bool updateAppointment(int id, const Appointment& updated);
    bool deleteAppointment(int id);
    bool cancelAppointment(int id);
    bool rescheduleAppointment(int id, const std::string& newDateTime);

    // Bills
    void addBill(const Bill& b);
    bool updateBill(int id, const Bill& updated);
    bool deleteBill(int id);
    Bill getHighestBill() const;

    // File I/O
    void saveAll(const std::string& dataDir = "data/");
    void loadAll(const std::string& dataDir = "data/");
};
