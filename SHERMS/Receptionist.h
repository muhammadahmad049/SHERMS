#pragma once
#include <iostream>
#include <string>
#include "PatientManager.h"

class Receptionist {
private:
	PatientManager& patMgr;

public:
	Receptionist(PatientManager& p) : patMgr(p) {}

	void registerPatient(const Patient& p) { patMgr.registerPatient(p); }

	void searchPatient(int id) { patMgr.searchPatient(id); }

	void updatePatient(const Patient& p) { patMgr.updatePatient(p); }
};
