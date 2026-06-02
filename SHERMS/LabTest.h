#pragma once
#include <string>
#include <sstream>

struct LabTest {
	int id{0};
	int patientId{0};
	std::string testType;
	std::string status; // Pending, Completed
	std::string result;
	std::string normalRange;

	std::string toCSV() const {
		std::ostringstream ss;
		ss << id << "," << patientId << "," << testType << "," << status << "," << result << "," << normalRange;
		return ss.str();
	}

	static LabTest fromCSV(const std::string& line) {
		std::istringstream ss(line);
		LabTest lt;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) lt.id = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) lt.patientId = std::stoi(token);
		std::getline(ss, lt.testType, ',');
		std::getline(ss, lt.status, ',');
		std::getline(ss, lt.result, ',');
		std::getline(ss, lt.normalRange, ',');
		return lt;
	}

	void display() const {
		std::cout << "Lab Test ID:" << id << " | Patient:" << patientId << " | " << testType 
				  << " | Status:" << status << " | Result:" << result << "\n";
	}
};
