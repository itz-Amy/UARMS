#pragma once
#include "Person.h"

public ref class Faculty : public Person {
private:
    String^ staffNumber;
    int departmentId;

public:
    Faculty() {
        departmentId = 0;
    }

    // Setters
    void SetStaffNumber(String^ value) {
        staffNumber = value;
    }

    void SetDepartmentId(int value) {
        departmentId = value;
    }

    // Getters
    String^ GetStaffNumber() {
        return staffNumber;
    }

    int GetDepartmentId() {
        return departmentId;
    }

    // Implements the abstract method from Person
    virtual String^ GetRole() override {
        return "Faculty";
    }
};