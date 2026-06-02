#pragma once
#include <vector>
#include "AuditLog.h"
#include <iostream>
#include <ctime>
#include <sstream>

class AuditManager {
private:
	std::vector<AuditLog> logs;
	int nextId{1};

	std::string getTimestamp() const {
		time_t now = time(nullptr);
		struct tm* timeinfo = localtime(&now);
		char buffer[80];
		strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
		return std::string(buffer);
	}

public:
	void logAction(int userId, const std::string& username, const std::string& action, const std::string& details) {
		AuditLog al{nextId++, userId, username, action, details, getTimestamp()};
		logs.push_back(al);
	}

	void displayAllLogs() const {
		std::cout << "\x1b[1;35m--- Audit Logs ---\x1b[0m\n";
		for (const auto& log : logs) {
			log.display();
		}
	}

	void displayLogsForUser(const std::string& username) const {
		std::cout << "--- Logs for " << username << " ---\n";
		for (const auto& log : logs) {
			if (log.username == username) log.display();
		}
	}

	int getTotalActionCount() const { return logs.size(); }
};
