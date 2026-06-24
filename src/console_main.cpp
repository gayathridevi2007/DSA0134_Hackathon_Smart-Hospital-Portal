#include <iostream>
#include <string>
#include <limits>
#include "include/HospitalSystem.h"

using namespace std;

void pause(){ cout<<"\nPress Enter to continue..."; cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

void showHeader(){
    cout << "========================================\n";
    cout << "  Smart Hospital Patient Management v1.0\n";
    cout << "========================================\n";
}

int readInt(const string& prompt){
    int v; while(true){ cout<<prompt; if(cin>>v){ cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; } else { cout<<"Invalid input. Try again.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); } }
}

double readDouble(const string& prompt){
    double v; while(true){ cout<<prompt; if(cin>>v){ cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; } else { cout<<"Invalid input. Try again.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); } }
}

string readLine(const string& prompt){ string s; cout<<prompt; getline(cin, s); return s; }

void printPatients(HospitalSystem& sys){
    cout<<"-- Patients --\n";
    for(auto p: sys.patients){
        cout<<"["<<p->id<<"] "<<p->name<<" Age:"<<p->age<<" Disease:"<<p->disease<<" DocID:"<<p->assignedDoctorId<<"\n";
    }
}

void printDoctors(HospitalSystem& sys){
    cout<<"-- Doctors --\n";
    for(auto d: sys.doctors){
        cout<<"["<<d->id<<"] "<<d->name<<" Spec:"<<d->specialization<<" Exp:"<<d->experience<<" Avail:"<<d->availability<<"\n";
    }
}

void printAppointments(HospitalSystem& sys){
    cout<<"-- Appointments --\n";
    for(auto &a: sys.appointments){
        cout<<"["<<a.id<<"] P:"<<a.patientId<<" D:"<<a.doctorId<<" "<<a.dateTime<<" ("<<a.status<<")\n";
    }
}

void printBills(HospitalSystem& sys){
    cout<<"-- Bills --\n";
    for(auto &b: sys.bills){
        cout<<"["<<b.id<<"] P:"<<b.patientId<<" Total:$"<<b.total()<<"\n";
    }
}

int main(){
    HospitalSystem sys;
    sys.loadAll("data/");
    while(true){
        system("cls");
        showHeader();
        cout<<"1) Patients  2) Doctors  3) Appointments  4) Billing  5) Reports  6) Save  0) Exit\n";
        int ch = readInt("Select: ");
        if(ch==0) break;
        try{
            if(ch==1){
                while(true){
                    cout<<"\nPatients Menu: 1-Add 2-View 3-Update 4-Delete 0-Back\n";
                    int c = readInt("Choice: ");
                    if(c==0) break;
                    if(c==1){
                        int id = readInt("ID: ");
                        string name = readLine("Name: ");
                        int age = readInt("Age: ");
                        string gender = readLine("Gender: ");
                        string contact = readLine("Contact: ");
                        string disease = readLine("Disease: ");
                        int did = readInt("Assigned Doctor ID: ");
                        Patient* p = new Patient(id, name, age, gender, contact, disease, did);
                        sys.addPatient(p);
                        cout<<"Added.\n";
                    } else if(c==2){ printPatients(sys); pause(); }
                    else if(c==3){ int id = readInt("ID to update: "); string name = readLine("New name: "); int age = readInt("New age: "); string gender = readLine("Gender: "); string contact = readLine("Contact: "); string disease = readLine("Disease: "); int did = readInt("Doctor ID: "); Patient tmp(id, name, age, gender, contact, disease, did); if(sys.updatePatient(id,tmp)) cout<<"Updated.\n"; else cout<<"Not found.\n"; }
                    else if(c==4){ int id = readInt("ID to delete: "); if(sys.deletePatient(id)) cout<<"Deleted.\n"; else cout<<"Not found.\n"; }
                }
            } else if(ch==2){
                while(true){
                    cout<<"\nDoctors Menu: 1-Add 2-View 3-Update 4-Delete 0-Back\n";
                    int c = readInt("Choice: "); if(c==0) break;
                    if(c==1){ int id = readInt("ID: "); string name = readLine("Name: "); string spec = readLine("Spec: "); int exp = readInt("Experience: "); string avail = readLine("Availability: "); int age = readInt("Age: "); string gender = readLine("Gender: "); string contact = readLine("Contact: "); Doctor* d = new Doctor(id, name, age, gender, contact, spec, exp, avail); sys.addDoctor(d); cout<<"Added.\n"; }
                    else if(c==2){ printDoctors(sys); pause(); }
                    else if(c==3){ int id = readInt("ID to update: "); string name = readLine("New name: "); string spec = readLine("Spec: "); int exp = readInt("Exp: "); string avail = readLine("Avail: "); int age = readInt("Age: "); string gender = readLine("Gender: "); string contact = readLine("Contact: "); Doctor tmp(id, name, age, gender, contact, spec, exp, avail); if(sys.updateDoctor(id,tmp)) cout<<"Updated.\n"; else cout<<"Not found.\n"; }
                    else if(c==4){ int id = readInt("ID to delete: "); if(sys.deleteDoctor(id)) cout<<"Deleted.\n"; else cout<<"Not found.\n"; }
                }
            } else if(ch==3){
                while(true){ cout<<"\nAppointments: 1-Book 2-View 3-Cancel 4-Reschedule 0-Back\n"; int c = readInt("Choice: "); if(c==0) break; if(c==1){ int id = readInt("ID: "); int pid = readInt("Patient ID: "); int did = readInt("Doctor ID: "); string dt = readLine("DateTime: "); sys.addAppointment(Appointment(id,pid,did,dt,"Scheduled")); cout<<"Booked.\n"; } else if(c==2){ printAppointments(sys); pause(); } else if(c==3){ int id = readInt("ID to cancel: "); if(sys.cancelAppointment(id)) cout<<"Cancelled.\n"; else cout<<"Not found.\n"; } else if(c==4){ int id = readInt("ID to reschedule: "); string ndt = readLine("New DateTime: "); if(sys.rescheduleAppointment(id, ndt)) cout<<"Rescheduled.\n"; else cout<<"Not found.\n"; } }
            } else if(ch==4){
                while(true){ cout<<"\nBilling: 1-Generate 2-View 0-Back\n"; int c = readInt("Choice: "); if(c==0) break; if(c==1){ int id = readInt("Bill ID: "); int pid = readInt("Patient ID: "); double cons = readDouble("Consultation: "); double med = readDouble("Medicine: "); double lab = readDouble("Lab: "); Bill b(id,pid,cons,med,lab); sys.addBill(b); cout<<"Generated. Total: $"<<b.total()<<"\n"; } else if(c==2){ printBills(sys); pause(); } }
            } else if(ch==5){
                cout<<"\nReports:\n"; cout<<"Patients: "<<sys.patients.size()<<"\nDoctors: "<<sys.doctors.size()<<"\nAppointments: "<<sys.appointments.size()<<"\nRevenue: $"; double rev=0; for(auto &b: sys.bills) rev+=b.total(); cout<<rev<<"\n"; pause();
            } else if(ch==6){ sys.saveAll("data/"); cout<<"Saved to data/\n"; pause(); }
        }catch(exception &ex){ cout<<"Error: "<<ex.what()<<"\n"; pause(); }
    }
    sys.saveAll("data/");
    cout<<"Exiting. Data saved.\n";
    return 0;
}
