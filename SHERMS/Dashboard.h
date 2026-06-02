#pragma once
#include <iostream>
#include "PatientManager.h"
#include "DoctorManager.h"
#include "BedManager.h"
#include "InventoryManager.h"
#include "BillingManager.h"

class Dashboard {
private:
	PatientManager& patMgr;
	DoctorManager& docMgr;
	BedManager& bedMgr;
	InventoryManager& invMgr;
	BillingManager& billMgr;

public:
	Dashboard(PatientManager& p, DoctorManager& d, BedManager& b, InventoryManager& i, BillingManager& bi)
		: patMgr(p), docMgr(d), bedMgr(b), invMgr(i), billMgr(bi) {}

	void displayRealTimeDashboard() const {
		std::cout << "\x1b[1;36m";
		std::cout << "╔════════════════════════════════════════╗\n";
		std::cout << "║   SHERMS - Real-Time Hospital Monitor   ║\n";
		std::cout << "╚════════════════════════════════════════╝\n";
		std::cout << "\x1b[0m";

		std::cout << "\x1b[1;33m[STATISTICS]\x1b[0m\n";
		std::cout << "  • Active Patients: " << patMgr.getAll().size() << "\n";
		std::cout << "  • Available Doctors: " << docMgr.getAll().size() << "\n";
		std::cout << "  • Total Beds: " << bedMgr.getAll().size() << "\n";

		int occupiedBeds = 0;
		for (const auto& b : bedMgr.getAll()) {
			if (b.occupied) occupiedBeds++;
		}
		std::cout << "  • Occupied Beds: " << occupiedBeds << " / " << bedMgr.getAll().size() << "\n";

		double occupancyRate = bedMgr.getAll().empty() ? 0.0 : (100.0 * occupiedBeds) / bedMgr.getAll().size();
		std::cout << "  • Bed Occupancy Rate: " << occupancyRate << "%\n";

		std::cout << "\x1b[1;32m[FINANCIAL]\x1b[0m\n";
		std::cout << "  • Total Revenue: $" << billMgr.getTotalRevenue() << "\n";

		std::cout << "\x1b[1;35m[ALERTS]\x1b[0m\n";
		std::cout << "  ⚠ Check inventory and expiry status below\n";
	}

	void displayAnalytics() const {
		std::cout << "\x1b[1;34m--- Hospital Analytics ---\x1b[0m\n";
		auto patients = patMgr.getAll();
		auto doctors = docMgr.getAll();

		std::cout << "Total Patients: " << patients.size() << "\n";
		std::cout << "Total Doctors: " << doctors.size() << "\n";
		std::cout << "Patients per Doctor: " << (doctors.empty() ? 0 : patients.size() / doctors.size()) << "\n";

		int criticalCount = 0, urgentCount = 0, stableCount = 0;
		for (const auto& p : patients) {
			if (p.severity == 1) criticalCount++;
			else if (p.severity == 2) urgentCount++;
			else stableCount++;
		}
		std::cout << "\nDisease Distribution:\n";
		std::cout << "  • Critical: " << criticalCount << "\n";
		std::cout << "  • Urgent: " << urgentCount << "\n";
		std::cout << "  • Stable: " << stableCount << "\n";
	}
};
