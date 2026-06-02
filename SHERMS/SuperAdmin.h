#pragma once
#include <string>
#include <iostream>
#include "DoctorManager.h"
#include "PatientManager.h"
#include "BedManager.h"
#include "ReportManager.h"

class SuperAdmin {
private:
	std::string password;
	DoctorManager& docMgr;
	PatientManager& patMgr;
	BedManager& bedMgr;

public:
	SuperAdmin(const std::string& pwd, DoctorManager& d, PatientManager& p, BedManager& b)
		: password(pwd), docMgr(d), patMgr(p), bedMgr(b) {}

	bool authenticate(const std::string& attempt) const { return attempt == password; }

	void addDoctor(const Doctor& d) { docMgr.addDoctor(d); std::cout << "Doctor added by SuperAdmin\n"; }
	void removeDoctor(int id) { docMgr.removeDoctor(id); }

	void addBed(const Bed& b) { bedMgr.addBed(b); std::cout << "Bed added by SuperAdmin\n"; }
	void removeBed(int id) { bedMgr.removeBed(id); }

	void viewAllDoctors() const { docMgr.displayDoctors(); }
	void viewAllBeds() const { bedMgr.displayBeds(); }
	void viewAllPatients() const {
		auto pts = patMgr.getAll();
		for (const auto& p : pts) p.display();
	}

	void generateReport() const { ReportManager::generateReport(); }
};
