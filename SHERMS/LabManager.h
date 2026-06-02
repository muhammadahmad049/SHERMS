#pragma once
#include <vector>
#include "LabTest.h"
#include <iostream>

class LabManager {
private:
	std::vector<LabTest> tests;
	int nextId{1};

public:
	void requestTest(int patientId, const std::string& testType) {
		LabTest lt{nextId++, patientId, testType, "Pending", "", ""};
		tests.push_back(lt);
		std::cout << "Lab test requested: " << testType << " for patient " << patientId << "\n";
	}

	void completeTest(int testId, const std::string& result, const std::string& normal) {
		for (auto& lt : tests) {
			if (lt.id == testId) {
				lt.status = "Completed";
				lt.result = result;
				lt.normalRange = normal;
				std::cout << "Test completed\n";
				return;
			}
		}
	}

	void displayPending() const {
		std::cout << "--- Pending Tests ---\n";
		for (const auto& lt : tests) {
			if (lt.status == "Pending") lt.display();
		}
	}

	void displayCompleted() const {
		std::cout << "--- Completed Tests ---\n";
		for (const auto& lt : tests) {
			if (lt.status == "Completed") lt.display();
		}
	}

	void displayAll() const {
		for (const auto& lt : tests) lt.display();
	}
};
