## UML Class Diagram (Mermaid)

```mermaid
classDiagram
    class Person {
        +int id
        +std::string name
        +int age
        +std::string gender
        +std::string contact
        +virtual void displayDetails() = 0
    }
    class Patient {
        +std::string disease
        +int assignedDoctorId
        +void displayDetails()
    }
    class Doctor {
        +std::string specialization
        +int experience
        +std::string availability
        +void displayDetails()
    }
    class Appointment {
        +int id
        +int patientId
        +int doctorId
        +std::string dateTime
        +std::string status
    }
    class Bill {
        +int id
        +int patientId
        +double consultation
        +double medicine
        +double lab
        +double total()
        +Bill operator+(const Bill&)
        +bool operator>(const Bill&)
    }
    Person <|-- Patient
    Person <|-- Doctor
    HospitalSystem o-- Patient
    HospitalSystem o-- Doctor
    HospitalSystem o-- Appointment
    HospitalSystem o-- Bill
```

## Flowchart (Overview)

```mermaid
flowchart TD
    Start --> Dashboard
    Dashboard -->|Manage| Patients
    Dashboard -->|Manage| Doctors
    Dashboard -->|Manage| Appointments
    Dashboard -->|Manage| Billing
    Patients -->|CRUD| FileSystem
    Doctors -->|CRUD| FileSystem
    Appointments -->|CRUD| FileSystem
    Billing -->|Generate| FileSystem
    FileSystem --> End
```
```