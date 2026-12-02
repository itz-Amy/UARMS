#pragma once
using namespace System;

public ref class Person abstract {
protected:
    int id;
    String^ firstName;
    String^ lastName;
    String^ email;
    String^ dob;
    String^ gender;
    String^ phone;
    String^ address;

public:
    // Constructor
    Person() {
        id = 0;
    }

    // Setters
    void SetId(int value) {
        id = value;
    }

    void SetFirstName(String^ value) {
        firstName = value;
    }

    void SetLastName(String^ value) {
        lastName = value;
    }

    void SetEmail(String^ value) {
        if (value == nullptr || !value->Contains("@")) {
            throw gcnew ArgumentException("Invalid email address");
        }
        email = value;
    }

    void SetDOB(String^ value) {
        dob = value;
    }

    void SetGender(String^ value) {
        gender = value;
    }

    void SetPhone(String^ value) {
        phone = value;
    }

    void SetAddress(String^ value) {
        address = value;
    }

    // Getters
    int GetId() {
        return id;
    }

    String^ GetFirstName() {
        return firstName;
    }

    String^ GetLastName() {
        return lastName;
    }

    String^ GetEmail() {
        return email;
    }

    String^ GetDOB() {
        return dob;
    }

    String^ GetGender() {
        return gender;
    }

    String^ GetPhone() {
        return phone;
    }

    String^ GetAddress() {
        return address;
    }

    // Get full name
    String^ GetFullName() {
        return firstName + " " + lastName;
    }

    // Abstract method: subclasses must implement this
    virtual String^ GetRole() abstract;
};