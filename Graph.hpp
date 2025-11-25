#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>
#include <limits>
#include <queue>
#include <utility>

class Graph {
private:
    // Adjacency list:
    // city -> vector of (neighbor, distance)
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>> adj;

public:
    Graph();

    // Add a city to the graph
    void addCity(const std::string& city);

    // Add a bidirectional road between cities
    void addEdge(const std::string& city1, const std::string& city2, int distance);

    // Check if a city exists in the graph
    bool hasCity(const std::string& city) const;

    // Dijkstra's algorithm (from MA3)
    // Returns: map city -> min distance from source
    std::unordered_map<std::string, int> dijkstra(const std::string& source) const;

    // Get all city names (used by Hospital system)
    std::vector<std::string> getCities() const;

    // Get neighbors of a city (used to build network)
    const std::vector<std::pair<std::string, int>>&
    getNeighbors(const std::string& city) const;
};

#endif