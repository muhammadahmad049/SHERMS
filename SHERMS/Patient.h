#pragma once
#include <iostream>
#include <string>
#include <sstream>

class Patient {
public:
    int id{0};
    std::string name;
    int age{0};
    std::string condition;
    int severity{3}; // 1-critical,2-urgent,3-stable
    std::string status; // Waiting, InTreatment, Discharged
    std::string email;
    std::string phone;
    std::string address;

    Patient() = default;
    Patient(int i, const std::string& n, int a, const std::string& c, int s, const std::string& st,
            const std::string& e = "", const std::string& p = "", const std::string& addr = "")
        : id(i), name(n), age(a), condition(c), severity(s), status(st), email(e), phone(p), address(addr) {}

    void display() const {
        std::cout << "----- Patient Profile -----\n";
        std::cout << "ID: " << id << " | Name: " << name << " | Age: " << age << "\n";
        std::cout << "Condition: " << condition << " | Severity: " << severity << " | Status: " << status << "\n";
        if (!email.empty()) std::cout << "Email: " << email << "\n";
        if (!phone.empty()) std::cout << "Phone: " << phone << "\n";
        if (!address.empty()) std::cout << "Address: " << address << "\n";
        std::cout << "---------------------------\n";
    }

    // CSV serialization (simple, no escaping)
    std::string toCSV() const {
        std::ostringstream ss;
        ss << id << "," << name << "," << age << "," << condition << "," << severity << "," << status
           << "," << email << "," << phone << "," << address;
        return ss.str();
    }

    static Patient fromCSV(const std::string& line) {
        std::istringstream ss(line);
        std::string token;
        Patient p;
        std::getline(ss, token, ','); if (!token.empty()) p.id = std::stoi(token);
        std::getline(ss, p.name, ',');
        std::getline(ss, token, ','); if (!token.empty()) p.age = std::stoi(token);
        std::getline(ss, p.condition, ',');
        std::getline(ss, token, ','); if (!token.empty()) p.severity = std::stoi(token);
        std::getline(ss, p.status, ',');
        std::getline(ss, p.email, ',');
        std::getline(ss, p.phone, ',');
        std::getline(ss, p.address, ',');
        return p;
    }
};
