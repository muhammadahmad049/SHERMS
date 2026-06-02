#pragma once
#include <vector>
#include "Vital.h"
#include <iostream>

class VitalMonitor {
private:
	std::vector<Vital> vitals;

public:
	void recordVital(const Vital& v) {
		vitals.push_back(v);
		if (v.isAbnormal()) {
			std::cout << "\x1b[31m[VITAL ALERT] Patient " << v.patientId << ": ";
			if (v.heartRate < 60 || v.heartRate > 100) std::cout << "HR=" << v.heartRate << " ";
			if (v.systolic < 90 || v.systolic > 180) std::cout << "BP=" << v.systolic << " ";
			if (v.oxygenLevel < 94) std::cout << "O2=" << v.oxygenLevel << " ";
			if (v.temperature > 38.5) std::cout << "TEMP=" << v.temperature << " ";
			std::cout << "\x1b[0m\n";
		}
	}

	void displayVitalsForPatient(int patientId) const {
		std::cout << "--- Vitals for Patient " << patientId << " ---\n";
		for (const auto& v : vitals) {
			if (v.patientId == patientId) v.display();
		}
	}

	void displayLatestVitals() const {
		if (!vitals.empty()) {
			vitals.back().display();
		}
	}

	void checkAbnormalVitals() const {
		std::cout << "\x1b[31m--- ABNORMAL VITALS ---\x1b[0m\n";
		bool found = false;
		for (const auto& v : vitals) {
			if (v.isAbnormal()) {
				v.display();
				found = true;
			}
		}
		if (!found) std::cout << "All vitals normal\n";
	}
};
