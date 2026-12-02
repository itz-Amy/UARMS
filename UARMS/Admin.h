#pragma once
#include "Person.h"

public ref class Admin : public Person {
private:
	String^ staffNumber;
	String^ position;

public:
	Admin() {
	}

	// Setters
	void SetStaffNumber(String^ value) {
		staffNumber = value;
	}

	void SetPosition(String^ value) {
		position = value;
	}

	// Getters
	String^ GetStaffNumber() {
		return staffNumber;
	}

	String^ GetPosition() {
		return position;
	}

	// Implements the abstract method from Person
	virtual String^ GetRole() override {
		return "Admin";
	}
};