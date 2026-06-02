#pragma once
#include "PatientManager.h"
#include "DoctorManager.h"
#include "BedManager.h"
#include "ReportManager.h"
#include <iostream>

class AdminRole {
private:
	PatientManager& patMgr;
	DoctorManager& docMgr;
	BedManager& bedMgr;

public:
	AdminRole(PatientManager& p, DoctorManager& d, BedManager& b) : patMgr(p), docMgr(d), bedMgr(b) {}

	void assignBedToPatient(int bedId, int patientId) {
		Bed* bed = bedMgr.findById(bedId);
		Patient* pat = patMgr.getPatient(patientId);
		if (!bed) { std::cout<<"Bed not found\n"; return; }
		if (!pat) { std::cout<<"Patient not found\n"; return; }
		bed->occupied = true;
		pat->status = "Admitted";
		bedMgr.updateBed(*bed);
		patMgr.updatePatient(*pat);
		std::cout<<"Assigned bed "<<bedId<<" to patient "<<patientId<<"\n";
	}

	void generateReport() { ReportManager::generateReport(); }
};
