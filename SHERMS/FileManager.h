#pragma once
#include <fstream>
#include <iostream>
#include <vector>
#include <filesystem>
#include "Patient.h"
#include "Doctor.h"
#include "Bed.h"

class FileManager {
public:
    static void ensureDataDir() {
        std::filesystem::path dir("data");
        if (!std::filesystem::exists(dir)) {
            std::filesystem::create_directory(dir);
        }
    }

    static void appendLine(const std::string& path, const std::string& line) {
        ensureDataDir();
        std::ofstream file(path, std::ios::app);
        if (!file.is_open()) {
            std::cerr << "Warning: Could not open " << path << "\n";
            return;
        }
        file << line << "\n";
    }

    static void savePatient(const Patient& p) { appendLine("data/patients.csv", p.toCSV()); }
    static void saveDoctor(const Doctor& d) { appendLine("data/doctors.csv", d.toCSV()); }
    static void saveBed(const Bed& b) { appendLine("data/beds.csv", b.toCSV()); }

    static std::vector<Patient> loadPatients() {
        ensureDataDir();
        std::vector<Patient> out;
        std::ifstream file("data/patients.csv");
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            out.push_back(Patient::fromCSV(line));
        }
        return out;
    }

    static std::vector<Doctor> loadDoctors() {
        ensureDataDir();
        std::vector<Doctor> out;
        std::ifstream file("data/doctors.csv");
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            out.push_back(Doctor::fromCSV(line));
        }
        return out;
    }

    static std::vector<Bed> loadBeds() {
        ensureDataDir();
        std::vector<Bed> out;
        std::ifstream file("data/beds.csv");
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            out.push_back(Bed::fromCSV(line));
        }
        return out;
    }

    static void overwritePatients(const std::vector<Patient>& pts) {
        ensureDataDir();
        std::ofstream file("data/patients.csv", std::ios::trunc);
        for (const auto& p : pts) file << p.toCSV() << "\n";
    }

    static void overwriteDoctors(const std::vector<Doctor>& docs) {
        ensureDataDir();
        std::ofstream file("data/doctors.csv", std::ios::trunc);
        for (const auto& d : docs) file << d.toCSV() << "\n";
    }

    static void overwriteBeds(const std::vector<Bed>& beds) {
        ensureDataDir();
        std::ofstream file("data/beds.csv", std::ios::trunc);
        for (const auto& b : beds) file << b.toCSV() << "\n";
    }
};
