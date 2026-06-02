#pragma once
#include <string>
#include <sstream>

struct AuditLog {
	int id{0};
	int userId{0};
	std::string username;
	std::string action;
	std::string details;
	std::string timestamp;

	std::string toCSV() const {
		std::ostringstream ss;
		ss << id << "," << userId << "," << username << "," << action << "," << details << "," << timestamp;
		return ss.str();
	}

	static AuditLog fromCSV(const std::string& line) {
		std::istringstream ss(line);
		AuditLog al;
		std::string token;
		std::getline(ss, token, ','); if (!token.empty()) al.id = std::stoi(token);
		std::getline(ss, token, ','); if (!token.empty()) al.userId = std::stoi(token);
		std::getline(ss, al.username, ',');
		std::getline(ss, al.action, ',');
		std::getline(ss, al.details, ',');
		std::getline(ss, al.timestamp, ',');
		return al;
	}

	void display() const {
		std::cout << "Log ID:" << id << " | User:" << username << " | Action:" << action 
				  << " | Details:" << details << " | Time:" << timestamp << "\n";
	}
};
