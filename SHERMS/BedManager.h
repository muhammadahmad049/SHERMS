#pragma once
#include <vector>
#include <algorithm>
#include "Bed.h"
#include "FileManager.h"

class BedManager {
private:
    std::vector<Bed> beds;

public:
    BedManager() { beds = FileManager::loadBeds(); }

    void addBed(const Bed& b) { beds.push_back(b); FileManager::overwriteBeds(beds); }

    std::vector<Bed> getAll() const { return beds; }

    void displayBeds() const { for (const auto& b : beds) { b.display(); std::cout << "\n"; } }

    Bed* findById(int id) {
        for (auto& b : beds) if (b.id == id) return &b;
        return nullptr;
    }

    void updateBed(const Bed& bed) {
        for (auto& b : beds) if (b.id == bed.id) { b = bed; FileManager::overwriteBeds(beds); return; }
    }

    void removeBed(int id) {
        beds.erase(std::remove_if(beds.begin(), beds.end(), [&](const Bed& b){ return b.id == id; }), beds.end());
        FileManager::overwriteBeds(beds);
    }
};
