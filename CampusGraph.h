#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;

// A graph of campus buildings. Each building is a node, and
// the walkways between them are the edges.
class CampusGraph {
public:
    // adds a building if it isn't already in the graph
    bool addBuilding(const string& name);
    // true if the building is already in the graph
    bool hasBuilding(const string& name) const;
    // adds a walkway between two buildings (both must exist)
    bool addConnection(const string& from, const string& to);

    void displayGraph() const;   // prints every building and its neighbors
    void displayStats() const;   // prints building/walkway counts
    void BFS(const string& start) const; // breadth-first walk from a building

    // shortest route between two buildings, empty if there isn't one
    vector<string> shortestPath(const string& start, const string& end) const;
    void displayShortestPath(const string& start, const string& end) const;
    void connectivityReport() const; // checks if the whole campus is connected

private:
    map<string, set<string>> adjList_; // building -> buildings next to it
    int edgeCount_ = 0; // how many walkways there are in total
};

#endif
