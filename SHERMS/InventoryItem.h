#pragma once
#include <string>
#include <sstream>

struct InventoryItem {
	int id{0};
	std::string itemName;
	std::string category; // Medicine, Equipment, Supplies
	int quantity{0};
	int reorderLevel{10};
	double unitCost{0.0};
	std::string expiryDate;

	std::string toCSV() const {
		std::ostringstream ss;
		ss << id << "," << itemName << "," << category << "," << quantity << "," << reorderLevel << "," << unitCost << "," << expiryDate;
		return ss.str();
	}

	static InventoryItem fromCSV(const std::string& line) {
		std::istringstream ss(line);
		InventoryItem ii;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) ii.id = std::stoi(token);
		std::getline(ss, ii.itemName, ',');
		std::getline(ss, ii.category, ',');
		std::getline(ss, token, ','); if (!token.empty()) ii.quantity = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) ii.reorderLevel = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) ii.unitCost = std::stod(token);
		std::getline(ss, ii.expiryDate, ',');
		return ii;
	}

	bool isLowStock() const { return quantity < reorderLevel; }
	bool isExpiring() const { return !expiryDate.empty() && expiryDate < "2025-12-31"; }

	void display() const {
		std::cout << "Item:" << itemName << " | Qty:" << quantity << " | Reorder:" << reorderLevel;
		if (isLowStock()) std::cout << " [LOW STOCK]";
		if (isExpiring()) std::cout << " [EXPIRING]";
		std::cout << "\n";
	}
};
