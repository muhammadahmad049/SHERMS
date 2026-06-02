#pragma once
#include <string>
#include <sstream>
#include <iostream>

struct Vital {
	int patientId{0};
	int heartRate{0};
	int systolic{0};
	int diastolic{0};
	double temperature{0.0};
	int oxygenLevel{0};
	std::string timestamp;

	std::string toCSV() const {
		std::ostringstream ss;
		ss << patientId << "," << heartRate << "," << systolic << "," << diastolic << "," << temperature << "," << oxygenLevel << "," << timestamp;
		return ss.str();
	}

	static Vital fromCSV(const std::string& line) {
		std::istringstream ss(line);
		Vital v;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) v.patientId = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) v.heartRate = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) v.systolic = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) v.diastolic = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) v.temperature = std::stod(token);
		std::getline(ss, token, ','); if (!token.empty()) v.oxygenLevel = std::stoi(token);
		std::getline(ss, v.timestamp, ',');
		return v;
	}

	bool isAbnormal() const {
		return (heartRate < 60 || heartRate > 100) ||
			   (systolic < 90 || systolic > 180) ||
			   (oxygenLevel < 94) ||
			   (temperature > 38.5);
	}

	void display() const {
		std::cout << "Vitals (Patient " << patientId << "): HR=" << heartRate << " BP=" << systolic << "/" << diastolic
				  << " Temp=" << temperature << " O2=" << oxygenLevel << "% " << (isAbnormal() ? "[ALERT]" : "[NORMAL]") << "\n";
	}
};
