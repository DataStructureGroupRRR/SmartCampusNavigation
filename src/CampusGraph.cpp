// CampusGraph.cpp

// Implementation of the CampusGraph class: loading, display, statistics, and BFS 

#include "CampusGraph.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <algorithm>

#include "StringUtil.h"

using namespace std;
using namespace scn;

// Constructor 
CampusGraph::CampusGraph(): connectionCount(0) {
}

// Adds a building after trimming, rejects empty name and case insensitive duplicates
bool CampusGraph::AddBuilding(const std::string& building, std::string& reason) {
    string trimmed = Trim(building);
    if (trimmed.empty()) {
        reason = "Empty building name";
        return false;
    }
    if (FindBuilding(trimmed) != -1) {
        reason = "duplicate building \"" + trimmed + "\" (matches \"" + CanonicalName(trimmed) + "\")";
        return false;
    }
    buildings.push_back(trimmed);
    connections.push_back(vector<int>());
    return true;
}

/**
Adds an undirected edge; rejects unknown buildings, self-loops, and duplicate edges. Returns true if successful, false if rejected, with reason set to an error message.
*/
bool CampusGraph::AddConnection(const std::string& building1, const std::string& building2, std::string& reason) {
    int index1 = FindBuilding(building1);
    int index2 = FindBuilding(building2);

    if (index1 == -1) {
        reason = "unknown building \"" + Trim(building1) + "\"";
        return false;
    }

    if (index2 == -1) {
        reason = "unknown building \"" + Trim(building2) + "\"";
        return false;
    }

    if (index1 == index2) {
        reason = "connection from \"" + Trim(building1) + "\" to itself";
        return false;
    }

    for (size_t i = 0; i < connections[index1].size(); ++i) {
        if (connections[index1][i] == index2) {
            reason = "duplicate connection from \"" + Trim(building1) + "\" to \"" + Trim(building2) + "\"";
            return false;
        }
    }

    connections[index1].push_back(index2);
    connections[index2].push_back(index1);
    ++connectionCount;
    return true;

}

// Loads buildings.txt from the given directory
LoadCounts CampusGraph::LoadFromFile(const std::string& dir) {
    const string filename = "buildings.txt";
    LoadCounts counts = {0, 0};

    ifstream file(dir + "/" + filename);

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << dir + "/" + filename << endl;
        return counts;
    }

    string line;
    int lineNum = 0;
    while (getline(file, line)){
        ++lineNum;
        if (IsBlankOrComment(line)) {
            continue;
        }
        
        string trimmed = Trim(line);
        string reason;
        bool accepted = false;

        if (trimmed.find('|') != string::npos) {
            reason = "wrong field count (expected 1 field)";
        } else {
            accepted = AddBuilding(trimmed, reason);
        }

        if (accepted) {
            ++counts.accepted;
        } else {
            ++counts.rejected;
            cerr << "Warning: " << filename << " line " << lineNum
                 << ": " << reason << endl;
        }
    }
    return counts;
}

// Loads connections.txt from the given directory
LoadCounts CampusGraph::LoadConnections(const std::string& dir) {
    const string filename = "connections.txt";
    LoadCounts counts = {0, 0};

    ifstream file(dir + "/" + filename);

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << dir + "/" + filename << endl;
        return counts;
    }

    string line;
    int lineNum = 0;
    while (getline(file, line)){
        ++lineNum;
        if (IsBlankOrComment(line)) {
            continue;
        }
        
        vector<string> fields = SplitFields(line, '|');
        string reason;
        bool accepted = false;

        if (fields.size() != 2) {
            reason = "wrong field count (expected 2 fields, found " + to_string(fields.size()) + ")";
        } else if(Trim(fields[0]).empty() || Trim(fields[1]).empty()) {
            reason = "empty building name";
        } else {
            accepted = AddConnection(fields[0], fields[1], reason);
        }

        if (accepted) {
            ++counts.accepted;
        } else {
            ++counts.rejected;
            cerr << "Warning: " << filename << " line " << lineNum << ": " << reason << endl;
        }
    }
    return counts;
}


// Case-insensitive search for a building, returning its index or -1 if not found
int CampusGraph::FindBuilding(const std::string& building) const { 
    string trimmed = Trim(building);
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (EqualsIgnoreCase(trimmed, buildings[i])) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// returns the building spellings from buildings.txt, or "" if not found
string CampusGraph::CanonicalName(const std::string& building) const {
    int index = FindBuilding(building);
    return index == -1 ? "" : buildings[index];
}

int CampusGraph::BuildingCount() const {
    return static_cast<int>(buildings.size());
}

int CampusGraph::ConnectionCount() const {
    return connectionCount;
}

//Degree = number of distinct neighbours
int CampusGraph::Degree(int index) const {
    return static_cast<int>(connections[index].size());
}

const string& CampusGraph::BuildingName(int index) const {
    return buildings[index];
}

const vector<int>& CampusGraph::Connections(int index) const {
    return connections[index];
}

// Prints every building with its neighbours in insertion order
void CampusGraph::Display() const{
    if (buildings.empty()) {
        cout << "No buildings in the graph." << endl;
        return;
    }

    cout << "Campus Graph:" << endl;
    for (size_t i = 0; i < buildings.size(); ++i) {
        cout << "Building: " << buildings[i] << endl;
        cout << "Connected to: ";
        if (connections[i].empty()) {
            cout << "(no connections)";
        } else {
            for (size_t j = 0; j < connections[i].size(); ++j) {
                if (j > 0) {
                    cout << ", ";
                }
                cout << buildings[connections[i][j]];
            }
        }
        cout << endl;
    }
}

// Prints total and each building's degree
void CampusGraph::DisplayCountsAndDegrees() const {
    cout << "Total buildings: " << BuildingCount() << endl;
    cout << "Total connections: " << ConnectionCount() << endl;
    if (buildings.empty()) {
        cout << "No buildings in the graph." << endl;
        return;
    }

    cout << "Building degrees:" << endl;
    for (size_t i = 0; i < buildings.size(); ++i) {
        cout << buildings[i] << ": " << Degree(static_cast<int>(i)) << endl;
    }
}

// Breadth-first seach using a queue and a visited array
// A building is marked visisted when it is added to the queue
void CampusGraph::Bfs(int startIndex, vector<BFSResultEntry>& visits) const {
    visits.clear();
    if (startIndex < 0 || startIndex >= BuildingCount()) {
        return;
    }

    vector<bool> visited(BuildingCount(), false);
    vector<int> distance(BuildingCount(), 0);
    queue<int> q;

    visited[startIndex] = true;
    q.push(startIndex);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
       
        BFSResultEntry v;
        v.building = buildings[current];
        v.distance = distance[current];
        visits.push_back(v);

        for (size_t i = 0; i < connections[current].size(); ++i) {
            int neighbor = connections[current][i];
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                distance[neighbor] = distance[current] + 1;
                q.push(neighbor);
            }
        }
    }
    
}

// Runs BFS from a typed building name and prints the results. 
void CampusGraph::DisplayReachable(const std::string& startName) const {

    if (Trim(startName).empty()) {
        cout << "Error: Building name cannot be empty." << endl;
        return;
    }

    int startIndex = FindBuilding(startName);
    if (startIndex == -1) {
        cout << "Error: Building \"" << Trim(startName) << "\" not found." << endl;
        return;
    }

    vector<BFSResultEntry> visits;
    Bfs(startIndex, visits);

    cout << "Reachable buildings from \"" << buildings[startIndex] << "\":" << endl;
    for (const auto& visit : visits) {
        cout << visit.building << " (distance: " << visit.distance << ")" << endl;
    }

    cout << "Reachable: " << visits.size() << " of " << BuildingCount() << " buildings." << endl;
}

// Track each building's first BFS parent so ties keep neighbor insertion order.
void CampusGraph::DisplayShortestPath(const string& startName,
                                      const string& destinationName) const {
    const string start = Trim(startName);
    const string destination = Trim(destinationName);
    bool invalid = false;
    const int startIndex = FindBuilding(start);
    const int destinationIndex = FindBuilding(destination);
    if (start.empty()) {
        cout << "Error: Starting building name cannot be empty." << endl;
        invalid = true;
    } else if (startIndex == -1) {
        cout << "Error: Unknown starting building \"" << start << "\"." << endl;
        invalid = true;
    }
    if (destination.empty()) {
        cout << "Error: Destination building name cannot be empty." << endl;
        invalid = true;
    } else if (destinationIndex == -1) {
        cout << "Error: Unknown destination building \"" << destination << "\"." << endl;
        invalid = true;
    }
    if (invalid) {
        return;
    }

    vector<int> parent(BuildingCount(), -1);
    queue<int> pending;
    parent[startIndex] = startIndex; // A parent also marks a building visited.
    pending.push(startIndex);
    while (!pending.empty() && parent[destinationIndex] == -1) {
        const int current = pending.front();
        pending.pop();
        for (int neighbor : connections[current]) {
            if (parent[neighbor] == -1) {
                parent[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }
    if (parent[destinationIndex] == -1) {
        cout << "No path exists from \"" << buildings[startIndex]
             << "\" to \"" << buildings[destinationIndex] << "\"." << endl;
        return;
    }

    vector<int> path;
    for (int current = destinationIndex; ; current = parent[current]) {
        path.push_back(current);
        if (current == startIndex) {
            break;
        }
    }
    reverse(path.begin(), path.end());
    cout << "Shortest path:" << endl;
    for (int index : path) {
        cout << buildings[index] << endl;
    }
    cout << "Number of connections: " << path.size() - 1 << endl;
}

// Explore each unvisited component once, including isolated vertices.
void CampusGraph::DisplayConnectivityReport() const {
    cout << "Graph connectivity report:" << endl;
    cout << "Total buildings: " << BuildingCount() << endl;
    cout << "Total connections: " << ConnectionCount() << endl;
    if (buildings.empty()) {
        cout << "No buildings in the graph." << endl;
        cout << "Highest degree: N/A" << endl;
        cout << "Isolated buildings: None" << endl;
        cout << "Connected components: 0" << endl;
        return;
    }

    int highestDegree = 0;
    for (int i = 0; i < BuildingCount(); ++i) {
        highestDegree = max(highestDegree, Degree(i));
    }
    cout << "Highest degree (" << highestDegree << "): ";
    bool first = true;
    for (int i = 0; i < BuildingCount(); ++i) {
        if (Degree(i) == highestDegree) {
            if (!first) cout << ", ";
            cout << buildings[i];
            first = false;
        }
    }
    cout << endl << "Isolated buildings: ";
    first = true;
    for (int i = 0; i < BuildingCount(); ++i) {
        if (Degree(i) == 0) {
            if (!first) cout << ", ";
            cout << buildings[i];
            first = false;
        }
    }
    if (first) cout << "None";
    cout << endl;

    vector<bool> visited(BuildingCount(), false);
    int components = 0;
    for (int i = 0; i < BuildingCount(); ++i) {
        if (visited[i]) continue;
        ++components;
        queue<int> pending;
        visited[i] = true;
        pending.push(i);
        while (!pending.empty()) {
            const int current = pending.front();
            pending.pop();
            for (int neighbor : connections[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
    }
    cout << "Connected components: " << components << endl;
}

