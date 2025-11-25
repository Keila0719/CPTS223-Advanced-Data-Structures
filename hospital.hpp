#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <string>
#include "pairing_heap.hpp"   // your mergeable priority queue
// or whatever your heap file is named

struct Patient {
    std::string name;
    int severity;
    std::string originCity; // where emergency occurred

    Patient() = default;
    Patient(std::string n, int s, std::string c)
        : name(n), severity(s), originCity(c) {}
};

// Comparison function for max-heap
// Higher severity = higher priority
struct PatientCompare {
    bool operator()(const Patient& a, const Patient& b) const {
        return a.severity < b.severity;
    }
};

class Hospital {
private:
    std::string city;                // Hospital location
    bool isOpen;                     // Status: open/closed
    PairingHeap<Patient, PatientCompare> queue;   // patient priority queue

public:
    // Constructors
    Hospital();
    Hospital(const std::string& cityName);

    // Getters
    std::string getCity() const;
    bool getStatus() const;

    // Set status
    void open();
    void close();

    // Queue operations
    void addPatient(const Patient& p);               // insert
    bool hasPatients() const;                       // empty?
    Patient peekNext() const;                       // get max
    Patient treatNext();                            // extract max

    // Merge queues (called when a hospital closes)
    void mergeQueue(Hospital& other);               // merge with another hospital's queue

    int patientCount() const;                       // number of patients

};

#endif
