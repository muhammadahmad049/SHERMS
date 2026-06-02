#pragma once
#include <unordered_map>
#include <iostream>
#include <vector>
#include "Patient.h"
#include "MinHeap.h"
#include "FileManager.h"

class PatientManager {
private:
    std::unordered_map<int, Patient> patients;
    MinHeap heap;

    void rebuildHeap() {
        heap = MinHeap();
        for (const auto& kv : patients) heap.insert(kv.second);
    }

public:
    PatientManager() {
        auto loaded = FileManager::loadPatients();
        for (const auto& p : loaded) patients[p.id] = p;
        rebuildHeap();
    }

    bool exists(int id) const { return patients.find(id) != patients.end(); }

    void registerPatient(const Patient& p) {
        patients[p.id] = p;
        rebuildHeap();
        FileManager::overwritePatients(getAll());
        std::cout << "Patient Registered Successfully\n";
    }

    void servePatient() {
        if (heap.empty()) {
            std::cout << "No Patients to Serve\n";
            return;
        }
        Patient p = heap.extractMin();
        std::cout << "Serving Patient:\n";
        p.display();
        // mark as InTreatment
        if (patients.find(p.id) != patients.end()) {
            patients[p.id].status = "InTreatment";
            FileManager::overwritePatients(getAll());
        }
    }

    Patient* getPatient(int id) {
        auto it = patients.find(id);
        if (it != patients.end()) return &it->second;
        return nullptr;
    }

    std::vector<Patient> getAll() const {
        std::vector<Patient> out;
        out.reserve(patients.size());
        for (const auto& kv : patients) out.push_back(kv.second);
        return out;
    }

    void updatePatient(const Patient& p) {
        if (patients.find(p.id) != patients.end()) {
            patients[p.id] = p;
            rebuildHeap();
            FileManager::overwritePatients(getAll());
            std::cout << "Patient Updated\n";
        }
    }

    void searchPatient(int id) const {
        auto it = patients.find(id);
        if (it != patients.end()) it->second.display();
        else std::cout << "Patient Not Found\n";
    }

    void removePatient(int id) {
        if (patients.erase(id) > 0) {
            rebuildHeap();
            FileManager::overwritePatients(getAll());
            std::cout << "Patient Removed\n";
        }
    }
};
