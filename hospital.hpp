#ifndef HOSPITAL_HPP
#define HOSPITAL_HPP

#include <string>
#include "PriorityQueue.hpp"
#include "Patient.hpp"

enum class HospitalStatus { OPEN, CLOSED };

class Hospital {
private:
    std::string name;
    HospitalStatus status;
    PriorityQueue<Patient> patientQueue;

public:
    // Constructors
    Hospital() = default;
    Hospital(const std::string& cityName) 
        : name(cityName), status(HospitalStatus::OPEN) {}

    // Accessors
    std::string getName() const { return name; }
    HospitalStatus getStatus() const { return status; }
    void setStatus(HospitalStatus s) { status = s; }

    int getPatientCount() const { return patientQueue.size(); }
    PriorityQueue<Patient>& getQueue() { return patientQueue; }
    const PriorityQueue<Patient>& getQueue() const { return patientQueue; }

    // Operations
    void addPatient(const Patient& p) { patientQueue.insert(p); }
    Patient treatPatient() { return patientQueue.pop(); }
    void mergePatients(Hospital& other) { patientQueue.merge(other.patientQueue); }
    void clearPatients() { patientQueue.clear(); }
};

#endif
