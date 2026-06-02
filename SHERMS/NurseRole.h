#pragma once
#include "PatientManager.h"
#include <iostream>

class NurseRole {
private:
	PatientManager& patMgr;
public:
	NurseRole(PatientManager& p) : patMgr(p) {}
	void updateVitals(int patientId, const std::string& vitals) {
		Patient* p = patMgr.getPatient(patientId);
		if (!p) { std::cout<<"Patient not found\n"; return; }
		p->condition += " | Vitals: " + vitals;
		patMgr.updatePatient(*p);
		std::cout<<"Vitals updated\n";
	}
};
