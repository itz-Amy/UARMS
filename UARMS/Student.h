#pragma once
#include "Person.h"

public ref class Student : public Person {
private:
	String^ indexNumber;
	int programmeId;
	int yearAdmitted;

public:
	Student() {
		programmeId = 0;
		yearAdmitted = 0;
	}

	// Setters
	void SetIndexNumber(String^ value) {
		indexNumber = value;
	}

	void SetProgrammeId(int value) {
		programmeId = value;
	}
	void SetYearAdmitted(int value) {
		yearAdmitted = value;
	}

	// Getters
	int GetYearAdmitted() {
		return yearAdmitted;
	}

	String^ GetIndexNumber() {
		return indexNumber;
	}

	int GetProgrammeId() {
		return programmeId;
	}

	virtual String^ GetRole() override {
		return "Student";
	}
};