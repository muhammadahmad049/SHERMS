#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include "Roles.h"

struct User {
	int id;
	std::string username;
	std::string password; // plaintext for demo only
	RoleType role;
};

class UserManager {
private:
	std::unordered_map<std::string, User> users; // username -> user
	int nextId{1};

public:
	UserManager() {
		// seed a superadmin if none
		if (users.empty()) {
			addUser("super", "superpw", RoleType::SuperAdmin);
			addUser("admin", "adminpw", RoleType::Admin);
			addUser("reception", "receppw", RoleType::Receptionist);
			addUser("doc", "docpw", RoleType::Doctor);
			addUser("nurse", "nursepw", RoleType::Nurse);
		}
	}

	void addUser(const std::string& username, const std::string& password, RoleType role) {
		User u{ nextId++, username, password, role };
		users[username] = u;
		std::cout << "User added: " << username << "\n";
	}

	void removeUser(const std::string& username) {
		users.erase(username);
	}

	User* authenticate(const std::string& username, const std::string& password) {
		auto it = users.find(username);
		if (it == users.end()) return nullptr;
		if (it->second.password == password) return &it->second;
		return nullptr;
	}

	void listUsers() const {
		for (const auto& kv : users) std::cout << kv.second.id << ": " << kv.second.username << " (" << (int)kv.second.role << ")\n";
	}
};
