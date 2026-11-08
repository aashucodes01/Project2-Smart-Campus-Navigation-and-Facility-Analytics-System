#include "CampusGraph.h"
#include <queue>
#include <algorithm>

// Only add it if the name isn't empty and we don't already have it
bool CampusGraph::addBuilding(const string& name) {
    if (name.empty() || hasBuilding(name)) return false;
    adjList_[name] = {};
    return true;
}

bool CampusGraph::hasBuilding(const string& name) const {
    return adjList_.count(name) > 0;
}

// A walkway goes both ways. Both buildings need to exist, they can't
// be the same building, and they can't already be connected.
bool CampusGraph::addConnection(const string& from, const string& to) {
    if (!hasBuilding(from) || !hasBuilding(to) ||
        from == to || adjList_.at(from).count(to)) return false;

    adjList_[from].insert(to);
    adjList_[to].insert(from);
    edgeCount_++;
    return true;
}

// Print every building and what's next to it
void CampusGraph::displayGraph() const {
    for (const auto& b : adjList_) {
        cout << b.first << ": ";
        if (b.second.empty()) cout << "No connections";
        for (const auto& neighbor : b.second) cout << neighbor << " ";
        cout << '\n';
    }
}

void CampusGraph::displayStats() const {
    cout << "Buildings: " << adjList_.size()
         << "\nWalkways: " << edgeCount_ << '\n';

    // how many walkways each building has
    for (const auto& b : adjList_)
        cout << b.first << " degree: " << b.second.size() << '\n';
}

// Walk out from the start, nearest buildings first
void CampusGraph::BFS(const string& start) const {
    if (!hasBuilding(start)) {
        cout << "Building not found\n";
        return;
    }

    queue<string> q;
    map<string, int> dist;
    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        string cur = q.front();
        q.pop();

        cout << cur << " (distance " << dist[cur] << ")\n";

        for (const auto& next : adjList_.at(cur)) {
            if (!dist.count(next)) {
                dist[next] = dist[cur] + 1;
                q.push(next);
            }
        }
    }
    cout << "Reachable buildings: " << dist.size() << '\n';
}

