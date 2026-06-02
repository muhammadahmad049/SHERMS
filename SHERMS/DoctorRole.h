#pragma once
#include "Patient.h"
#include "PatientManager.h"
#include <iostream>

class DoctorRole {
private:
	PatientManager& patMgr;
public:
	DoctorRole(PatientManager& p) : patMgr(p) {}
	void addDiagnosis(int patientId, const std::string& note) {
		Patient* p = patMgr.getPatient(patientId);
		if (!p) { std::cout<<"Patient not found\n"; return; }
		// for demo append to condition - in real system use structured medical record
		p->condition += " | Note: " + note;
		patMgr.updatePatient(*p);
		std::cout<<"Diagnosis added\n";
	}
};
