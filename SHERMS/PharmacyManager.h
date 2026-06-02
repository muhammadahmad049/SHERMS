#pragma once
#include <vector>
#include "Prescription.h"
#include <iostream>

class PharmacyManager {
private:
	std::vector<Prescription> prescriptions;

public:
	void addPrescription(const Prescription& p) {
		prescriptions.push_back(p);
		std::cout << "Prescription added\n";
	}

	void displayPrescriptionsForPatient(int patientId) const {
		std::cout << "--- Prescriptions for Patient " << patientId << " ---\n";
		for (const auto& p : prescriptions) {
			if (p.patientId == patientId) p.display();
		}
	}

	void displayAll() const {
		for (const auto& p : prescriptions) p.display();
	}

	bool validateMedicineAvailable(const std::string& medicine) const {
		// Simplified: assume all medicines available for demo
		return true;
	}

	std::string suggestAlternative(const std::string& medicine) const {
		// Rule-based alternatives
		if (medicine == "Aspirin") return "Ibuprofen";
		if (medicine == "Paracetamol") return "Acetaminophen";
		return "No alternative";
	}
};
