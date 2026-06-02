#pragma once
#include <string>
#include <sstream>
#include <vector>

struct BillItem {
	std::string description;
	double amount{0.0};
};

struct Bill {
	int id{0};
	int patientId{0};
	std::vector<BillItem> items;
	double totalAmount{0.0};
	std::string status; // Pending, Paid, Partially Paid
	std::string dueDate;

	double calculateTotal() const {
		double sum = 0.0;
		for (const auto& item : items) sum += item.amount;
		return sum;
	}

	std::string toCSV() const {
		std::ostringstream ss;
		ss << id << "," << patientId << "," << calculateTotal() << "," << status << "," << dueDate;
		return ss.str();
	}

	static Bill fromCSV(const std::string& line) {
		std::istringstream ss(line);
		Bill b;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) b.id = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) b.patientId = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) b.totalAmount = std::stod(token);
		std::getline(ss, b.status, ',');
		std::getline(ss, b.dueDate, ',');
		return b;
	}

	void display() const {
		std::cout << "Bill ID:" << id << " | Patient:" << patientId << " | Total: $" << calculateTotal() 
				  << " | Status:" << status << "\n";
	}
};
