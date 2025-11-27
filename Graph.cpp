#include "Graph.hpp"
#include <queue>
#include <iostream>
#include <set>

const int INF = numeric_limits<int>::max();

//
void Graph::addCity(const string& name) {
    adjList[name] = vector<Edge>(); // initialize empty adjacency list
    hospitals[name] = Hospital(name);
}

//
void Graph::addEdge(const string& from, const string& to, int distance) {
    // Add which cities are adjacent to which cities and the distance between them
    adjList[from].push_back({to, distance});
    adjList[to].push_back({from, distance}); // undirected
}

// This checks if the hospital 
bool Graph::hasHospital(const string& city) const {
    return hospitals.find(city) != hospitals.end();
}

// Getter for the city's hospital
Hospital& Graph::getHospital(const string& city) {
    return hospitals.at(city);
}

// Getter to get the hospital status
HospitalStatus Graph::getHospitalStatus(const string& city) const {
    // Store the information under that city name if it exists in the hospitals map
    auto it = hospitals.find(city);
    // Check if the inserted city exists in the map
    if (it != hospitals.end())
        // if it does exist, return its status
        return it->second.getStatus();
    // If the inserted city doesn't exist in the map, return close
    return HospitalStatus::CLOSED; // fallback
}

// Setter for hospital status
void Graph::setHospitalStatus(const string& city, HospitalStatus status) {
    // setting the status of the city's hospital
    hospitals[city].setStatus(status);
}

// Getter to get all the hospital
map<string, Hospital>& Graph::getAllHospitals() {
    return hospitals;
}

// Getter to get neighboring city
vector<Edge> Graph::getNeighbors(const string &city) const
{
    auto it = adjList.find(city);
    if (it != adjList.end()) {
        return it->second;
    } else {
        return {}; // empty vector if city not found
    }
}

// Dijkstra copied from MA3 and adjusted so it will also work in this program
// The comments with * at the beginning will show the adjustments I made from what I had in MA3
map<string, int> Graph::dijkstra(const string& start, const vector<string>& closedHospitals) {
    map<string, int> distances;
    // This is used to track if we visited the cities and have already have the shortest path for that city
    map<string, bool> visited;
    // Initialize all distances to infinity
    // *Adjusted const string &city: city -> const auto &pair : adjList so it will fit with the names in this program
    for (const auto &pair : adjList)
    {
        // *Since we don't have a vector cities unlike ma3, we will get the city from the adjist. replace city -> pair.first so we can access the city for each pair
        // initialize all the distances of cities to inf
        distances[pair.first] = INF;
        // initialize all the bool visited as false for all cities
        visited[pair.first] = false;
    }
    distances[start] = 0;

    // TODO: Implement Dijkstra's algorithm here
    // Creating a priority queue (min-heap) so to select the next closest unvisited city
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> minPriorityQueue;

    // Add the start to start to distance. Since the start to start is itself, it will have distance 0
    minPriorityQueue.push({0, start});

    // Loop until the priority queue is empty
    while(!minPriorityQueue.empty()){
        // Get the current node information from the top of the priorityQueue
        pair<int, string> top = minPriorityQueue.top();
        // get the city from that top
        string city = top.second;
        // After creating the copy of the top of the priorityQueue, pop it
        minPriorityQueue.pop();

        // This will check if we already visited and found the shortest path for the city or not
        if(visited[city]){
            //If yes, skip it
            continue;
        }
        // make it to true to show that we visited
        visited[city] = true;
        // We will loop for each edge, the neighbor cities, connected to current city
        for(const Edge &edge : getNeighbors(city)){
            // The new distance is found by the shortest distance it took to reach the current city + the distance from current city to the edge
            int newDist = distances[city] + edge.weight;

            // Check if the new distance shorter than the existing distance
            if (newDist < distances[edge.destination]){
                // If yes, replace the new distance with the old distance
                distances[edge.destination] = newDist;
                // and push it to the priority queue
                minPriorityQueue.push({newDist, edge.destination});
            }
        }
    }
    return distances;
}

// Precompute shortest paths for all cities
void Graph::precomputeAllPairsShortestPaths() {
    for (const auto& pair : adjList) {
        // get the city from the current pair
        string city = pair.first;
        // find the shortest past for each adjacent cities from the current city
        shortestPaths[city] = dijkstra(city);
    }
}

// This allows to get the nearest open hospital to city
string Graph::getNearestOpenHospital(const string& city) const {
    // Get the distance paths from city to other cities from shortestPath
    auto dist = shortestPaths.at(city);  

    string nearest = "";
    int bestDistance = 0;     // will be replaced on first hit
    bool found = false;       // tracks if we found ANY open hospital

    // Check which open hospital from city has the shortest path
    for (const auto& pair : dist) {
        const string& hospital = pair.first;   // key
        int d = pair.second;                   // value
        // Check if the current hospital is open
        if (getHospitalStatus(hospital) == HospitalStatus::OPEN) {
            // If it's the first open city, save the information into nearest and bestDistance so we can do comparison
            if (!found) {
                nearest = hospital;
                bestDistance = d;
                // Make found to true to indicate there is at least one open hospital
                found = true;
            } else if (d < bestDistance) { // Do comparison, compare the distances to find the shortest distance
                // If the current hospital is shorter than the previously saved information, update information
                nearest = hospital;
                bestDistance = d;
            }
        }
    }
    // return the nearest open hospital
    return nearest;   // empty string if none found
}