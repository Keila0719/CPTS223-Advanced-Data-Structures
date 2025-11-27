#ifndef PATIENT_HPP
#define PATIENT_HPP

#include <string>

class Patient {
private:
    std::string name;
    int severity;       // 1 (minor) to 10 (critical)
    std::string originCity;

public:
    // Constructors
    Patient() = default;
    //
    Patient(const std::string& n, int s, const std::string& city)
        : name(n), severity(s), originCity(city) {}

    // Accessors
    std::string getName() const { return name; }
    int getSeverity() const { return severity; }
    std::string getOriginCity() const { return originCity; }

    // Comparison for max heap (higher severity = higher priority)
    bool operator<(const Patient& other) const {
        return severity < other.severity;
    }
};

#endif