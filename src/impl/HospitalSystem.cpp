#include "../include/HospitalSystem.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <filesystem>

using namespace std;

static string toLower(const string& text){
    string lower = text;
    transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c){ return std::tolower(c); });
    return lower;
}

static bool containsCaseInsensitive(const string& source, const string& needle){
    return toLower(source).find(toLower(needle)) != string::npos;
}

static bool isValidDateTime(const string& dateTime){
    if(dateTime.empty()) return false;
    if(dateTime.size() < 10) return false;
    if(dateTime.find('-') == string::npos || dateTime.find(':') == string::npos) return false;
    return true;
}

Person::Person(int id_, const string& name_, int age_, const string& gender_, const string& contact_)
: id(id_), name(name_), age(age_), gender(gender_), contact(contact_){
    cout << "[Ctor] Person created: " << id << " - " << name << "\n";
}

Person::~Person(){
    cout << "[Dtor] Person destroyed: " << id << " - " << name << "\n";
}

HospitalSystem::HospitalSystem(){}

HospitalSystem::~HospitalSystem(){
    for(auto p: patients) delete p;
    for(auto d: doctors) delete d;
}

void HospitalSystem::addPatient(Patient* p){
    if(!p) throw runtime_error("Patient object is null");
    if(p->id <= 0) throw runtime_error("Invalid patient ID");
    if(p->name.empty() || p->gender.empty() || p->contact.empty() || p->disease.empty()) throw runtime_error("Patient fields cannot be empty");
    if(p->age <= 0) throw runtime_error("Invalid age");
    patients.push_back(p);
}

std::vector<Patient*> HospitalSystem::searchPatientsByName(const string& name) const {
    std::vector<Patient*> matches;
    for(auto p: patients){
        if(containsCaseInsensitive(p->name, name) || containsCaseInsensitive(p->disease, name)) matches.push_back(p);
    }
    return matches;
}

Patient* HospitalSystem::searchPatient(int id){
    for(auto p: patients) if(p->id == id) return p;
    return nullptr;
}

Patient* HospitalSystem::searchPatient(const string& name){
    for(auto p: patients) if(p->name == name) return p;
    return nullptr;
}

bool HospitalSystem::updatePatient(int id, const Patient& updated){
    Patient* p = searchPatient(id);
    if(!p) return false;
    if(updated.name.empty() || updated.gender.empty() || updated.contact.empty() || updated.disease.empty()) throw runtime_error("Patient fields cannot be empty");
    if(updated.age <= 0) throw runtime_error("Invalid age");
    p->name = updated.name;
    p->age = updated.age;
    p->gender = updated.gender;
    p->contact = updated.contact;
    p->disease = updated.disease;
    p->assignedDoctorId = updated.assignedDoctorId;
    return true;
}

bool HospitalSystem::deletePatient(int id){
    auto it = std::find_if(patients.begin(), patients.end(), [&](Patient* p){return p->id==id;});
    if(it==patients.end()) return false;
    delete *it;
    patients.erase(it);
    return true;
}

void HospitalSystem::addDoctor(Doctor* d){
    if(!d) throw runtime_error("Doctor object is null");
    if(d->id <= 0) throw runtime_error("Invalid doctor ID");
    if(d->name.empty() || d->gender.empty() || d->contact.empty() || d->specialization.empty() || d->availability.empty()) throw runtime_error("Doctor fields cannot be empty");
    if(d->experience < 0) throw runtime_error("Negative experience");
    doctors.push_back(d);
}

void HospitalSystem::addDoctor(int id, const std::string& name, int age, const std::string& gender,
                               const std::string& contact, const std::string& specialization,
                               int experience, const std::string& availability) {
    addDoctor(new Doctor(id, name, age, gender, contact, specialization, experience, availability));
}

Doctor* HospitalSystem::searchDoctor(int id){
    for(auto d: doctors) if(d->id == id) return d;
    return nullptr;
}

Doctor* HospitalSystem::searchDoctor(const string& name){
    for(auto d: doctors) if(d->name == name) return d;
    return nullptr;
}

std::vector<Doctor*> HospitalSystem::searchDoctorsBySpecialization(const string& specialization) const {
    std::vector<Doctor*> matches;
    for(auto d: doctors){
        if(containsCaseInsensitive(d->specialization, specialization) || containsCaseInsensitive(d->name, specialization)) matches.push_back(d);
    }
    return matches;
}

Doctor* HospitalSystem::recommendDoctor(const string& disease) const {
    string lower = toLower(disease);
    std::vector<std::string> mapping = {
        "heart:Cardiologist",
        "eye:Ophthalmologist",
        "skin:Dermatologist",
        "bone:Orthopedic",
        "child:Pediatrician"
    };
    string specialization;
    for(const auto& item : mapping){
        size_t pos = item.find(':');
        if(pos == string::npos) continue;
        string key = item.substr(0,pos);
        string spec = item.substr(pos+1);
        if(lower.find(key) != string::npos){ specialization = spec; break; }
    }
    if(specialization.empty()) return nullptr;
    for(auto d: doctors){
        if(containsCaseInsensitive(d->specialization, specialization) && containsCaseInsensitive(d->availability, "available")) return d;
    }
    for(auto d: doctors){
        if(containsCaseInsensitive(d->specialization, specialization)) return d;
    }
    return nullptr;
}

bool HospitalSystem::updateDoctor(int id, const Doctor& updated){
    Doctor* d = searchDoctor(id);
    if(!d) return false;
    if(updated.name.empty() || updated.gender.empty() || updated.contact.empty() || updated.specialization.empty() || updated.availability.empty()) throw runtime_error("Doctor fields cannot be empty");
    if(updated.experience < 0) throw runtime_error("Negative experience");
    d->name = updated.name;
    d->age = updated.age;
    d->gender = updated.gender;
    d->contact = updated.contact;
    d->specialization = updated.specialization;
    d->experience = updated.experience;
    d->availability = updated.availability;
    return true;
}

bool HospitalSystem::deleteDoctor(int id){
    auto it = std::find_if(doctors.begin(), doctors.end(), [&](Doctor* d){return d->id==id;});
    if(it==doctors.end()) return false;
    delete *it;
    doctors.erase(it);
    return true;
}

void HospitalSystem::addAppointment(const Appointment& a){
    if(a.id <= 0 || a.patientId<=0 || a.doctorId<=0) throw runtime_error("Invalid appointment IDs");
    if(a.dateTime.empty() || !isValidDateTime(a.dateTime)) throw runtime_error("Invalid appointment date");
    if(!searchPatient(a.patientId)) throw runtime_error("Patient ID not found");
    if(!searchDoctor(a.doctorId)) throw runtime_error("Doctor ID not found");
    appointments.push_back(a);
}

bool HospitalSystem::updateAppointment(int id, const Appointment& updated){
    auto it = std::find_if(appointments.begin(), appointments.end(), [&](const Appointment& a){return a.id==id;});
    if(it==appointments.end()) return false;
    if(updated.patientId<=0 || updated.doctorId<=0) throw runtime_error("Invalid appointment IDs");
    if(updated.dateTime.empty() || !isValidDateTime(updated.dateTime)) throw runtime_error("Invalid appointment date");
    if(!searchPatient(updated.patientId)) throw runtime_error("Patient ID not found");
    if(!searchDoctor(updated.doctorId)) throw runtime_error("Doctor ID not found");
    it->patientId = updated.patientId;
    it->doctorId = updated.doctorId;
    it->dateTime = updated.dateTime;
    it->status = updated.status;
    return true;
}

bool HospitalSystem::deleteAppointment(int id){
    auto it = std::find_if(appointments.begin(), appointments.end(), [&](const Appointment& a){return a.id==id;});
    if(it==appointments.end()) return false;
    appointments.erase(it);
    return true;
}

bool HospitalSystem::cancelAppointment(int id){
    auto it = std::find_if(appointments.begin(), appointments.end(), [&](const Appointment& a){return a.id==id;});
    if(it==appointments.end()) return false;
    it->status = "Cancelled";
    return true;
}

bool HospitalSystem::rescheduleAppointment(int id, const string& newDateTime){
    auto it = std::find_if(appointments.begin(), appointments.end(), [&](const Appointment& a){return a.id==id;});
    if(it==appointments.end()) return false;
    if(newDateTime.empty() || !isValidDateTime(newDateTime)) throw runtime_error("Invalid appointment date");
    it->dateTime = newDateTime;
    it->status = "Rescheduled";
    return true;
}

void HospitalSystem::addBill(const Bill& b){
    if(b.id <= 0 || b.patientId <= 0) throw runtime_error("Invalid bill data");
    if(!searchPatient(b.patientId)) throw runtime_error("Patient ID not found");
    if(b.consultation < 0 || b.medicine < 0 || b.lab < 0) throw runtime_error("Negative bill amount");
    bills.push_back(b);
}

bool HospitalSystem::updateBill(int id, const Bill& updated){
    auto it = std::find_if(bills.begin(), bills.end(), [&](const Bill& b){ return b.id == id; });
    if(it == bills.end()) return false;
    if(updated.patientId <= 0) throw runtime_error("Invalid bill data");
    if(!searchPatient(updated.patientId)) throw runtime_error("Patient ID not found");
    if(updated.consultation < 0 || updated.medicine < 0 || updated.lab < 0) throw runtime_error("Negative bill amount");
    it->patientId = updated.patientId;
    it->consultation = updated.consultation;
    it->medicine = updated.medicine;
    it->lab = updated.lab;
    return true;
}

bool HospitalSystem::deleteBill(int id){
    auto it = std::find_if(bills.begin(), bills.end(), [&](const Bill& b){ return b.id == id; });
    if(it == bills.end()) return false;
    bills.erase(it);
    return true;
}

Bill HospitalSystem::getHighestBill() const {
    if(bills.empty()) return Bill(-1, -1, 0.0, 0.0, 0.0);
    const Bill* best = &bills[0];
    for(const auto& bill : bills){
        if(bill > *best) best = &bill;
    }
    return *best;
}

static std::string csvEscape(const std::string& s){
    std::string out = s;
    std::replace(out.begin(), out.end(), ',', ';');
    return out;
}

void HospitalSystem::saveAll(const string& dataDir){
    std::filesystem::create_directories(dataDir);
    // patients
    ofstream pf(dataDir+"patients.txt");
    for(auto p: patients){
        pf << p->id << "," << csvEscape(p->name) << "," << p->age << "," << p->gender << "," << p->contact << "," << csvEscape(p->disease) << "," << p->assignedDoctorId << "\n";
    }
    pf.close();
    // doctors
    ofstream df(dataDir+"doctors.txt");
    for(auto d: doctors){
        df << d->id << "," << csvEscape(d->name) << "," << d->specialization << "," << d->experience << "," << d->availability << "," << d->age << "," << d->gender << "," << d->contact << "\n";
    }
    df.close();
    // appointments
    ofstream af(dataDir+"appointments.txt");
    for(auto &a: appointments){
        af << a.id << "," << a.patientId << "," << a.doctorId << "," << csvEscape(a.dateTime) << "," << a.status << "\n";
    }
    af.close();
    // bills
    ofstream bf(dataDir+"bills.txt");
    for(auto &b: bills){
        bf << b.id << "," << b.patientId << "," << b.consultation << "," << b.medicine << "," << b.lab << "\n";
    }
    bf.close();
}

void HospitalSystem::loadAll(const string& dataDir){
    patients.clear(); doctors.clear(); appointments.clear(); bills.clear();
    // patients
    ifstream pf(dataDir+"patients.txt");
    if(pf){
        string line;
        while(getline(pf,line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string token;
            int id; string name; int age; string gender; string contact; string disease; int assigned;
            getline(ss, token, ','); id = stoi(token);
            getline(ss, name, ',');
            getline(ss, token, ','); age = stoi(token);
            getline(ss, gender, ',');
            getline(ss, contact, ',');
            getline(ss, disease, ',');
            getline(ss, token, ','); assigned = stoi(token);
            patients.push_back(new Patient(id, name, age, gender, contact, disease, assigned));
        }
    }
    // doctors
    ifstream df(dataDir+"doctors.txt");
    if(df){
        string line;
        while(getline(df,line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string token; int id; string name; string spec; int exp; string avail; int age; string gender; string contact;
            getline(ss, token, ','); id = stoi(token);
            getline(ss, name, ',');
            getline(ss, spec, ',');
            getline(ss, token, ','); exp = stoi(token);
            getline(ss, avail, ',');
            getline(ss, token, ','); age = stoi(token);
            getline(ss, gender, ',');
            getline(ss, contact, ',');
            doctors.push_back(new Doctor(id, name, age, gender, contact, spec, exp, avail));
        }
    }
    // appointments
    ifstream af(dataDir+"appointments.txt");
    if(af){
        string line;
        while(getline(af,line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string token; int id; int pid; int did; string dt; string status;
            getline(ss, token, ','); id = stoi(token);
            getline(ss, token, ','); pid = stoi(token);
            getline(ss, token, ','); did = stoi(token);
            getline(ss, dt, ',');
            getline(ss, status, ',');
            appointments.emplace_back(id, pid, did, dt, status);
        }
    }
    // bills
    ifstream bf(dataDir+"bills.txt");
    if(bf){
        string line;
        while(getline(bf,line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string token; int id; int pid; double c,m,l;
            getline(ss, token, ','); id = stoi(token);
            getline(ss, token, ','); pid = stoi(token);
            getline(ss, token, ','); c = stod(token);
            getline(ss, token, ','); m = stod(token);
            getline(ss, token, ','); l = stod(token);
            bills.emplace_back(id, pid, c, m, l);
        }
    }
}
