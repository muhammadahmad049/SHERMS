#pragma once
#include <string>
#include <iostream>
#include "Prescription.h"

class PrescriptionSystem {
public:
	static bool validatePrescription(const Prescription& p) {
		if (p.medicine.empty() || p.dosage.empty() || p.frequency.empty()) {
			std::cout << "[VALIDATION ERROR] Missing prescription fields\n";
			return false;
		}
		if (p.durationDays <= 0 || p.durationDays > 365) {
			std::cout << "[VALIDATION ERROR] Invalid duration\n";
			return false;
		}
		return true;
	}

	static bool checkDrugInteraction(const std::string& medicine1, const std::string& medicine2) {
		// Rule-based drug interaction check
		if ((medicine1 == "Warfarin" && medicine2 == "Aspirin") ||
			(medicine1 == "Aspirin" && medicine2 == "Warfarin")) {
			std::cout << "[DRUG INTERACTION ALERT] " << medicine1 << " + " << medicine2 << " may interact\n";
			return true;
		}
		return false;
	}

	static bool checkAllergyConflict(const std::string& allergyHistory, const std::string& medicine) {
		if (allergyHistory.find(medicine) != std::string::npos) {
			std::cout << "[ALLERGY ALERT] Patient allergic to " << medicine << "\n";
			return true;
		}
		return false;
	}

	static void displayPrescriptionValidation(const Prescription& p) {
		std::cout << "Prescription Validation:\n";
		if (validatePrescription(p)) {
			std::cout << "[OK] Prescription structure valid\n";
		}
	}
};
