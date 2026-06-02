#pragma once
#include <iostream>
#include <string>
#include <sstream>

class Bed {
public:
    int id{0};
    std::string department;
    bool occupied{false};
    std::string roomNumber;

    Bed() = default;
    Bed(int i, const std::string& d, bool o, const std::string& rn = "") : id(i), department(d), occupied(o), roomNumber(rn) {}

    void display() const {
        std::cout << "----- Bed Info -----\n";
        std::cout << "ID: " << id << " | Department: " << department << " | Room: " << roomNumber << "\n";
        std::cout << "Occupied: " << (occupied ? "Yes" : "No") << "\n";
        std::cout << "---------------------\n";
    }

    std::string toCSV() const {
        std::ostringstream ss;
        ss << id << "," << department << "," << (occupied ? 1 : 0) << "," << roomNumber;
        return ss.str();
    }

    static Bed fromCSV(const std::string& line) {
        std::istringstream ss(line);
        Bed b;
        std::string token;
        std::getline(ss, token, ','); if (!token.empty()) b.id = std::stoi(token);
        std::getline(ss, b.department, ',');
        std::getline(ss, token, ','); if (!token.empty()) b.occupied = (token == "1");
        std::getline(ss, b.roomNumber, ',');
        return b;
    }
};
