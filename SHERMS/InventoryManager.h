#pragma once
#include <vector>
#include <unordered_map>
#include "InventoryItem.h"
#include <iostream>

class InventoryManager {
private:
	std::unordered_map<int, InventoryItem> inventory;
	int nextId{1};

public:
	void addItem(const std::string& name, const std::string& category, int qty, int reorder, double cost, const std::string& expiry) {
		InventoryItem ii{nextId++, name, category, qty, reorder, cost, expiry};
		inventory[ii.id] = ii;
	}

	void updateStock(int itemId, int newQty) {
		if (inventory.find(itemId) != inventory.end()) {
			inventory[itemId].quantity = newQty;
		}
	}

	void displayAll() const {
		for (const auto& kv : inventory) {
			kv.second.display();
		}
	}

	void checkLowStock() const {
		std::cout << "\x1b[33m--- LOW STOCK ALERTS ---\x1b[0m\n";
		bool found = false;
		for (const auto& kv : inventory) {
			if (kv.second.isLowStock()) {
				std::cout << "[ALERT] " << kv.second.itemName << " qty=" << kv.second.quantity << "\n";
				found = true;
			}
		}
		if (!found) std::cout << "All items in stock\n";
	}

	void checkExpiring() const {
		std::cout << "\x1b[31m--- EXPIRY ALERTS ---\x1b[0m\n";
		bool found = false;
		for (const auto& kv : inventory) {
			if (kv.second.isExpiring()) {
				std::cout << "[EXPIRY] " << kv.second.itemName << " expires: " << kv.second.expiryDate << "\n";
				found = true;
			}
		}
		if (!found) std::cout << "No expiring items\n";
	}
};
