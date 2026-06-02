#pragma once
#include <string>
#include <sstream>

struct Prescription {
	int id{0};
	int doctorId{0};
	int patientId{0};
	std::string medicine;
	std::string dosage;
	std::string frequency;
	int durationDays{0};
	std::string notes;

	std::string toCSV() const {
		std::ostringstream ss;
		ss << id << "," << doctorId << "," << patientId << "," << medicine << "," << dosage << "," << frequency << "," << durationDays << "," << notes;
		return ss.str();
	}

	static Prescription fromCSV(const std::string& line) {
		std::istringstream ss(line);
		Prescription p;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) p.id = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) p.doctorId = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) p.patientId = std::stoi(token);
		std::getline(ss, p.medicine, ',');
		std::getline(ss, p.dosage, ',');
		std::getline(ss, p.frequency, ',');
		std::getline(ss, token, ','); if (!token.empty()) p.durationDays = std::stoi(token);
		std::getline(ss, p.notes, ',');
		return p;
	}

	void display() const {
		std::cout << "Rx ID:" << id << " | Patient:" << patientId << " | Medicine:" << medicine 
				  << " | Dosage:" << dosage << " | Freq:" << frequency << "\n";
	}
};
