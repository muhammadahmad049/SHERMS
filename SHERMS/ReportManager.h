#pragma once
#include <fstream>
#include <iostream>
#include "FileManager.h"

class ReportManager {
public:
    static void generateReport() {
        FileManager::ensureDataDir();
        std::ofstream file("data/report.txt", std::ios::trunc);
        if (!file.is_open()) {
            std::cerr << "Warning: Could not open data/report.txt. Is the data folder missing?\n";
            return;
        }

        file << "=== SHERMS HOSPITAL REPORT ===\n\n";

        auto patients = FileManager::loadPatients();
        file << "-- Patients (" << patients.size() << ") --\n";
        for (const auto& p : patients) file << p.toCSV() << "\n";

        auto doctors = FileManager::loadDoctors();
        file << "\n-- Doctors (" << doctors.size() << ") --\n";
        for (const auto& d : doctors) file << d.toCSV() << "\n";

        auto beds = FileManager::loadBeds();
        file << "\n-- Beds (" << beds.size() << ") --\n";
        for (const auto& b : beds) file << b.toCSV() << "\n";

        std::cout << "Report Generated Successfully: data/report.txt\n";
    }
};
