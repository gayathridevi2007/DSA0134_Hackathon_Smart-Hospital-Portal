# OOP Concepts Demonstrated

- Abstract class: `Person` (pure virtual `displayDetails()`)
- Inheritance: `Patient` and `Doctor` derive from `Person`
- Runtime polymorphism: `Person* p = new Patient(); p->displayDetails();`
- Function overloading: `searchPatient(int)` and `searchPatient(std::string)`
- Operator overloading: `Bill::operator+` and `Bill::operator>`
- Dynamic memory: objects stored as pointers with `new` and cleaned in destructor
- Exception handling: custom thrown `std::runtime_error` when invalid data found
- File handling: CSV-style text files for persistence
