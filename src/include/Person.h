#pragma once
#include <string>

class Person {
public:
    int id;
    std::string name;
    int age;
    std::string gender;
    std::string contact;
    Person(int id_, const std::string& name_, int age_, const std::string& gender_, const std::string& contact_);
    virtual void displayDetails() = 0;
    virtual ~Person();
};
