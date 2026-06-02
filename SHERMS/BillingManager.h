#pragma once
#include <vector>
#include "Bill.h"
#include <iostream>

class BillingManager {
private:
	std::vector<Bill> bills;
	int nextId{1};

public:
	void generateBill(int patientId, const std::vector<BillItem>& items, const std::string& dueDate) {
		Bill b{nextId++, patientId, items, 0.0, "Pending", dueDate};
		for (const auto& item : items) b.totalAmount += item.amount;
		bills.push_back(b);
		std::cout << "Bill generated for patient " << patientId << " | Amount: $" << b.totalAmount << "\n";
	}

	void markAsPaid(int billId) {
		for (auto& b : bills) {
			if (b.id == billId) {
				b.status = "Paid";
				std::cout << "Bill marked as paid\n";
				return;
			}
		}
	}

	void displayBillsForPatient(int patientId) const {
		std::cout << "--- Bills for Patient " << patientId << " ---\n";
		for (const auto& b : bills) {
			if (b.patientId == patientId) b.display();
		}
	}

	double getTotalRevenue() const {
		double total = 0.0;
		for (const auto& b : bills) {
			if (b.status == "Paid") total += b.totalAmount;
		}
		return total;
	}

	void displayOutstandingBills() const {
		std::cout << "--- Outstanding Payments ---\n";
		double outstanding = 0.0;
		for (const auto& b : bills) {
			if (b.status != "Paid") {
				b.display();
				outstanding += b.totalAmount;
			}
		}
		std::cout << "Total Outstanding: $" << outstanding << "\n";
	}
};
