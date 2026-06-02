#pragma once
#include <iostream>
#include <string>
#include <sstream>

class Doctor {
public:
    int id{0};
    std::string name;
    std::string specialization;
    bool available{true};
    std::string phone;
    std::string email;

    Doctor() = default;
    Doctor(int i, const std::string& n, const std::string& s, bool a, const std::string& ph = "", const std::string& e = "")
        : id(i), name(n), specialization(s), available(a), phone(ph), email(e) {}

    void display() const {
        std::cout << "----- Doctor Profile -----\n";
        std::cout << "ID: " << id << " | Name: " << name << " | Specialization: " << specialization << "\n";
        std::cout << "Available: " << (available ? "Yes" : "No") << "\n";
        if (!phone.empty()) std::cout << "Phone: " << phone << "\n";
        if (!email.empty()) std::cout << "Email: " << email << "\n";
        std::cout << "--------------------------\n";
    }

    std::string toCSV() const {
        std::ostringstream ss;
        ss << id << "," << name << "," << specialization << "," << (available ? 1 : 0) << "," << phone << "," << email;
        return ss.str();
    }

    static Doctor fromCSV(const std::string& line) {
        std::istringstream ss(line);
        std::string token;
        Doctor d;
        std::getline(ss, token, ','); if (!token.empty()) d.id = std::stoi(token);
        std::getline(ss, d.name, ',');
        std::getline(ss, d.specialization, ',');
        std::getline(ss, token, ','); if (!token.empty()) d.available = (token == "1");
        std::getline(ss, d.phone, ',');
        std::getline(ss, d.email, ',');
        return d;
    }
};
