/*
 * PA5: Micro Project - Emergency Management System
 * CPTS 223 Advanced Data Structures
 * 
 * Skeleton Code - main.cpp
 * 
 * This file provides the basic REPL structure and command parsing.
 * You need to implement the actual functionality for each command.
 * 
 * AI USAGE POLICY:
 * - You MAY use AI assistance for: priority queue, graph structure, REPL logic
 * - You MUST NOT use AI for: Dijkstra's algorithm (use your MA3 implementation)
 */

#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// TODO: Include your header files here
#include "Graph.hpp"
#include "PriorityQueue.hpp"
#include "Hospital.hpp"
Graph graph;

// TODO: Define your global data structures here
// - Graph representing the hospital network
// - Container for hospitals (each with its priority queue)
// - Any other necessary data structures


/*
 * Initialize the hospital network graph with the 5 cities and their connections.
 * 
 * Cities: Pullman, Moscow, Colfax, Lewiston, Spokane
 * 
 * Connections:
 * - Pullman <-> Moscow: 8 miles
 * - Pullman <-> Colfax: 17 miles
 * - Pullman <-> Lewiston: 30 miles
 * - Moscow <-> Lewiston: 32 miles
 * - Moscow <-> Spokane: 85 miles
 * - Colfax <-> Spokane: 50 miles
 */
void initializeNetwork() {
    // TODO: Initialize your graph with cities and edges
    graph.addCity("Pullman");
    graph.addCity("Moscow");
    graph.addCity("Colfax");
    graph.addCity("Lewiston");
    graph.addCity("Spokane");

    graph.addEdge("Pullman", "Moscow", 8);
    graph.addEdge("Pullman", "Colfax", 17);
    graph.addEdge("Pullman", "Lewiston", 30);
    graph.addEdge("Moscow", "Lewiston", 32);
    graph.addEdge("Moscow", "Spokane", 85);
    graph.addEdge("Colfax", "Spokane", 50);

    // TODO: Initialize all hospitals as OPEN
    graph.setHospitalStatus("Pullman", HospitalStatus::OPEN);
    graph.setHospitalStatus("Moscow", HospitalStatus::OPEN);
    graph.setHospitalStatus("Colfax", HospitalStatus::OPEN);
    graph.setHospitalStatus("Lewiston", HospitalStatus::OPEN);
    graph.setHospitalStatus("Spokane", HospitalStatus::OPEN);

    // TODO: If pre-computing shortest paths, do it here using your MA3 Dijkstra's implementation
    graph.precomputeAllPairsShortestPaths();
    
    cout << "Hospital network initialized." << endl;
}


/*
 * Handle the emergency command.
 * Format: emergency "<name>" <severity> <city>
 * 
 * @param name - Patient name
 * @param severity - Severity level (1-10)
 * @param city - City where emergency occurred
 */
void handleEmergency(const string& name, int severity, const string& city) {
    // TODO: Find the nearest OPEN hospital to the given city

    // 1. Determine nearest OPEN hospital
    string chosenHospital;

    // - If the city's hospital is open, use it
    // - If closed, use Dijkstra's (or pre-computed distances) to find nearest open hospital
    if (graph.getHospitalStatus(city) == HospitalStatus::OPEN) {
        chosenHospital = city;
    }
    else {
        // Otherwise find the nearest open hospital using shortest path distances
        chosenHospital = graph.getNearestOpenHospital(city);

        if (chosenHospital.empty()) {
            cout << "ERROR: No open hospitals available!" << endl;
            return;
        }
    }
    
    // TODO: Add patient to the hospital's priority queue
    // - Patient should include: name, severity, original city

    // 2. Create the Patient object
    Patient p(name, severity, city);

    // 3. Add to that hospital's priority queue
    graph.getHospital(chosenHospital).addPatient(p);

    // TODO: Print confirmation message
    // Example: "Patient John Doe (severity 8) from Pullman admitted to Moscow hospital."

    // 4. Print confirmation message
    cout << "Patient " << name 
         << " (severity " << severity 
         << ") from " << city 
         << " admitted to " << chosenHospital 
         << " hospital." << endl;

    //cout << "TODO: Implement emergency command" << endl;
}


/*
 * Handle the hospital close command.
 * Format: hospital close <city>
 * 
 * @param city - City whose hospital to close
 */
void handleHospitalClose(const string& city) {
    // TODO: Mark the hospital as CLOSED

    // 1. Mark hospital as CLOSED
    graph.setHospitalStatus(city, HospitalStatus::CLOSED);

    // Get reference to the closing hospital
    Hospital& closingHospital = graph.getHospital(city);
    int transferCount = closingHospital.getPatientCount();
    
    // 2. If no patients, just print and return
    if (transferCount == 0) {
        cout << city << " hospital closed. No patients to transfer." << endl;
        return;
    }

    // TODO: If hospital has patients, transfer them to nearest open hospital
    // - Find nearest open hospital using Dijkstra's or pre-computed distances
    // - Merge the priority queues (this is where efficient merge is important!)

    // 3. Find nearest open hospital
    string destination = graph.getNearestOpenHospital(city);

    if (destination.empty()) {
        cout << "ERROR: No open hospitals available to transfer patients!" << endl;
        return;
    }

    Hospital& destHospital = graph.getHospital(destination);

    // 4. Merge the priority queues (pairing heap O(1) merge)
    destHospital.getQueue().merge(closingHospital.getQueue());
    
    // 5. Clear old queue (optional)
    closingHospital.clearPatients();

    // TODO: Print confirmation message
    // Example: "Pullman hospital closed. 3 patients transferred to Moscow hospital."

    // 6. Print confirmation
    cout << city << " hospital closed. "
         << transferCount << " patients transferred to "
         << destination << " hospital." << endl;

    //cout << "TODO: Implement hospital close command" << endl;
}


/*
 * Handle the hospital open command.
 * Format: hospital open <city>
 * 
 * @param city - City whose hospital to reopen
 */
void handleHospitalOpen(const string& city) {
    // TODO: Mark the hospital as OPEN

    // 1. Mark the hospital as OPEN
    graph.setHospitalStatus(city, HospitalStatus::OPEN);

    // TODO: Print confirmation message
    // Example: "Pullman hospital is now open."

    // 2. Print confirmation message
    cout << city << " hospital is now open." << endl;
    
    //cout << "TODO: Implement hospital open command" << endl;
}


/*
 * Handle the treat command.
 * Format: treat <city>
 * 
 * @param city - City whose hospital should treat next patient
 */
void handleTreat(const string& city) {
    // TODO: Check if hospital is open

    // 1. Check if hospital exists and is open
    Hospital& hospital = graph.getHospital(city);

    if (graph.getHospitalStatus(city) == HospitalStatus::CLOSED) {
        cout << city << " hospital is currently closed. Cannot treat patients." << endl;
        return;
    }

    // TODO: Extract highest priority patient from the queue (extractMax)
    // TODO: Handle edge cases (hospital closed, no patients)

    // 2. Check if there are patients waiting
    if (hospital.getPatientCount() == 0) {
        cout << city << " hospital has no patients waiting." << endl;
        return;
    }

    // 3. Extract highest priority patient (severity max)
    Patient p = hospital.getQueue().pop();

    // TODO: Print patient information
    // Example: "Treating Alice Smith (severity 9) originally from Pullman at Moscow hospital."
    
    // 4. Print treatment information
    cout << "Treating " << p.getName() 
         << " (severity " << p.getSeverity() 
         << ") originally from " << p.getOriginCity() 
         << " at " << city << " hospital." << endl;
    
    //cout << "TODO: Implement treat command" << endl;
}


/*
 * Handle the status command.
 * Format: status
 * 
 * Displays for each hospital:
 * - Hospital name/city
 * - Status (Open or Closed)
 * - Number of patients waiting
 * - Next patient info (if any): name, severity, original city
 */
void handleStatus() {
    // TODO: Loop through all hospitals
    
    // Loop through all hospitals in the graph
    for (const auto& pair : graph.getAllHospitals()) {
        const string& city = pair.first;
        const Hospital& hospital = pair.second;

        // TODO: For each hospital, display:
        // - Hospital name/city
        // - Status (OPEN or CLOSED)
        // - Number of patients waiting
        // - If patients waiting, show next patient (highest priority)
        
        // Example output format:
        // Hospital: Pullman, WA
        // Status: OPEN
        // Patients Waiting: 2
        // Next Patient: Alice Smith, Severity: 9, From: Pullman

        // Display hospital name/city
        cout << "Hospital: " << city << endl;

        // Display status
        // Get the hospital status and save it into status
        HospitalStatus status = graph.getHospitalStatus(city);
        // Checks if the HospitalStatus is OPEN, if yes it will print "OPEN" if not it will print "CLOSE"
        cout << "Status: " << (status == HospitalStatus::OPEN ? "OPEN" : "CLOSED") << endl;

        // Number of patients waiting
        // Gets the number of patient who are waiting at that hospital
        int patientCount = hospital.getPatientCount();
        // Display number of patients
        cout << "Patients Waiting: " << patientCount << endl;

        // Next patient info if any
        // If there are any patient waiting, print their informations
        if (patientCount > 0) {
            const Patient& next = hospital.getQueue().peek();
            cout << "Next Patient: " << next.getName()
                << ", Severity: " << next.getSeverity()
                << ", From: " << next.getOriginCity() << endl;
        }

        cout << "----------------------------------------" << endl;
        //cout << "TODO: Implement status command" << endl;
    }
}

/*
 * Parse and execute a command from user input.
 * 
 * @param input - The full command line entered by user
 * @return true if should continue, false if should quit
 */
bool processCommand(const string& input) {
    istringstream iss(input);
    string command;
    iss >> command;
    
    if (command == "quit" || command == "exit") {
        return false;
    }
    else if (command == "emergency") {
        // Parse: emergency "<name>" <severity> <city>
        string name;
        int severity;
        string city;
        
        // Handle quoted name
        char ch;
        iss >> ch; // Get opening quote
        if (ch == '"') {
            getline(iss, name, '"'); // Read until closing quote
        } else {
            // Name might not be quoted, read as single word
            iss.putback(ch);
            iss >> name;
        }
        
        iss >> severity >> city;
        
        if (severity < 1 || severity > 10) {
            cout << "Error: Severity must be between 1 and 10." << endl;
        } else {
            handleEmergency(name, severity, city);
        }
    }
    else if (command == "hospital") {
        string action, city;
        iss >> action >> city;
        
        if (action == "close") {
            handleHospitalClose(city);
        }
        else if (action == "open") {
            handleHospitalOpen(city);
        }
        else {
            cout << "Unknown hospital action: " << action << endl;
        }
    }
    else if (command == "treat") {
        string city;
        iss >> city;
        handleTreat(city);
    }
    else if (command == "status") {
        handleStatus();
    }
    else if (command == "help") {
        cout << "\nAvailable commands:" << endl;
        cout << "  emergency \"<name>\" <severity> <city> - Register new emergency" << endl;
        cout << "  hospital close <city>                 - Close a hospital" << endl;
        cout << "  hospital open <city>                  - Reopen a hospital" << endl;
        cout << "  treat <city>                          - Treat next patient" << endl;
        cout << "  status                                - Show all hospital status" << endl;
        cout << "  help                                  - Show this help message" << endl;
        cout << "  quit/exit                             - Exit the program" << endl;
        cout << endl;
    }
    else {
        cout << "Unknown command: " << command << endl;
        cout << "Type 'help' for available commands." << endl;
    }
    
    return true;
}


int main() {
    cout << "========================================" << endl;
    cout << "  Emergency Management System" << endl;
    cout << "  PA5 - CPTS 223" << endl;
    cout << "========================================" << endl;
    
    // Initialize the hospital network
    initializeNetwork();
    
    cout << "\nType 'help' for available commands." << endl;
    cout << "Type 'quit' or 'exit' to end the program.\n" << endl;
    
    // Main REPL loop
    string input;
    bool running = true;
    
    while (running) {
        cout << "> ";
        getline(cin, input);
        
        // Skip empty input
        if (input.empty()) {
            continue;
        }
        
        running = processCommand(input);
    }
    
    cout << "Exiting Emergency Management System. Goodbye!" << endl;
    
    return 0;
}
