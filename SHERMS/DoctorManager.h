#pragma once
#include <vector>
#include <algorithm>
#include "Doctor.h"
#include "FileManager.h"

class DoctorManager {
private:
    std::vector<Doctor> doctors;

public:
    DoctorManager() { doctors = FileManager::loadDoctors(); }

    void addDoctor(const Doctor& d) {
        doctors.push_back(d);
        FileManager::overwriteDoctors(doctors);
    }

    std::vector<Doctor> getAll() const { return doctors; }

    void displayDoctors() const {
        for (const auto& d : doctors) { d.display(); std::cout << "\n"; }
    }

    Doctor* findById(int id) {
        for (auto& d : doctors) if (d.id == id) return &d;
        return nullptr;
    }

    void updateDoctor(const Doctor& doc) {
        for (auto& d : doctors) if (d.id == doc.id) { d = doc; FileManager::overwriteDoctors(doctors); return; }
    }

    void removeDoctor(int id) {
        doctors.erase(std::remove_if(doctors.begin(), doctors.end(), [&](const Doctor& d){ return d.id == id; }), doctors.end());
        FileManager::overwriteDoctors(doctors);
    }
};
