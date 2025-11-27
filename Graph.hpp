#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include "Hospital.hpp"

using namespace std;

struct Edge {
    string destination; // matches cpp
    int weight;         // matches cpp
};

class Graph {
private:
    map<string, vector<Edge>> adjList;
    map<string, Hospital> hospitals;
    map<string, map<string, int>> shortestPaths;

public:
    Graph() = default;

    // --- Graph construction ---
    void addCity(const string& name);
    void addEdge(const string& from, const string& to, int distance);

    // --- Hospital management ---
    bool hasHospital(const string &city) const;
    Hospital& getHospital(const string& city);
    HospitalStatus getHospitalStatus(const string& city) const;
    void setHospitalStatus(const string& city, HospitalStatus status);
    map<string, Hospital>& getAllHospitals();

    // --- Neighbors ---
    vector<Edge> getNeighbors(const string& city) const;

    // --- Shortest path ---
    map<string, int> dijkstra(const string& start, const vector<string>& closedHospitals = {});
    void precomputeAllPairsShortestPaths();

    // --- Utility ---
    string getNearestOpenHospital(const string& city) const;
};

#endif
