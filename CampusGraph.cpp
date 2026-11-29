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
void CampusGraph::BFS(const string& input) const {
   
    string start;
    string searchName = input;
    
    // covert input to lover case
    for(char& c : searchName){
    c= tolower(static_cast<unsigned char>(c));
}

  // Search buildings ignoring capitalization.
    for (const auto& b : adjList_){
        string buildingName = b.first;

        for(char& c : buildingName){
            c = tolower(static_cast<unsigned char>(c));

        }

        if(buildingName == searchName){
            start = b.first;
            break;
        }

            }
            if (start.empty()){
                cout << "Building not found: " << input << endl;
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

// BFS again, but this time remember where we came from
// so we can trace the shortest route back
vector<string> CampusGraph::shortestPath(
    const string& start, const string& end) const {

    if (!hasBuilding(start) || !hasBuilding(end)) return {};

    queue<string> q;
    map<string, string> parent;
    set<string> visited = {start};
    q.push(start);

    while (!q.empty()) {
        string cur = q.front();
        q.pop();

        if (cur == end) break;

        for (const auto& next : adjList_.at(cur)) {
            if (visited.insert(next).second) {
                parent[next] = cur;
                q.push(next);
            }
        }
    }

    if (!visited.count(end)) return {};

    // walk backward from the end to build the path
    vector<string> path;
    for (string cur = end; cur != start; cur = parent.at(cur))
        path.push_back(cur);

    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

void CampusGraph::displayShortestPath(
    const string& start, const string& end) const {

    if (!hasBuilding(start)) {
    cout << "Building not found: " << start << endl;
    return;
    }

    if (!hasBuilding(end)) {
    cout << "Building not found: " << end << endl;
    return;
    }

    auto path = shortestPath(start, end);
    if (path.empty()) {
        cout << "No path found\n";
        return;
    }

    for (size_t i = 0; i < path.size(); i++) {
        if (i) cout << " -> ";
        cout << path[i];
    }
    cout << "\nDistance: " << path.size() - 1 << " walkways\n";
}

// Split the campus into connected groups and flag the loners
void CampusGraph::connectivityReport() const {
    set<string> visited;
    int groups = 0, isolated = 0, highest = -1;
    vector<string> busiest;
    vector<string> isolatedBuildings;

cout << "Total buildings: " << adjList_.size() << endl;
cout << "Total connections: " << edgeCount_ << endl;

    for (const auto& b : adjList_) {
        int degree = static_cast<int>(b.second.size());

       if (degree == 0) {
             isolated++;
            isolatedBuildings.push_back(b.first);
            }
        if (degree > highest) {
            highest = degree;
            busiest.clear();
        }
        if (degree == highest) busiest.push_back(b.first);

        if (visited.count(b.first)) continue;

        groups++;
        queue<string> q;
        q.push(b.first);
        visited.insert(b.first);

        cout << "Group " << groups << ": ";

        while (!q.empty()) {
            string cur = q.front();
            q.pop();
            cout << cur << " ";

            for (const auto& next : adjList_.at(cur)) {
                if (visited.insert(next).second)
                    q.push(next);
            }
        }
        cout << '\n';
    }

    cout << "Connected groups: " << groups
         << "\nIsolated buildings: " << isolated
         << "\nHighest degree: " << (highest < 0 ? 0 : highest)
         << '\n';

    cout << "Buildings with highest degree: ";
    for (const auto& name : busiest) cout << name << " ";
    cout << '\n';

    cout << "Isolated building names: ";

    if (isolatedBuildings.empty()) {
    cout << "None";
        }
    else {
    for (const auto& name : isolatedBuildings) {
        cout << name << " ";
    }
    }

cout << endl;
}
