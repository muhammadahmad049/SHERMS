#pragma once
#include <string>
#include <iostream>
#include "PriorityQueue.h"
#include "Patient.h"

class EmergencyTriageSystem {
private:
	PriorityQueue emergencyQueue;

public:
	std::string classifyPatient(const Patient& p) {
		if (p.severity == 1) return "CRITICAL";
		if (p.severity == 2) return "URGENT";
		return "STABLE";
	}

	void admitEmergencyPatient(const Patient& p) {
		emergencyQueue.enqueue(p);
		std::string classification = classifyPatient(p);
		std::cout << "\x1b[1;31m[EMERGENCY] Patient " << p.id << " admitted as " << classification << "\x1b[0m\n";
	}

	Patient treatNextEmergency() {
		if (emergencyQueue.empty()) {
			std::cout << "No emergency patients in queue\n";
			return Patient();
		}
		Patient p = emergencyQueue.dequeue();
		std::cout << "\x1b[1;32m[TREATMENT] Now treating patient " << p.id << " (Severity: " << p.severity << ")\x1b[0m\n";
		return p;
	}

	void displayEmergencyQueue() const {
		std::cout << "\x1b[1;35m--- Emergency Queue ---\x1b[0m\n";
		emergencyQueue.display();
	}
};
