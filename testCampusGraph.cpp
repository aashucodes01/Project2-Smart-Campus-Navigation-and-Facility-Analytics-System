/*
 * File:    testCampusGraph.cpp
 * Author:  Bishal KC (Member 2)
 * Purpose: Tests for CampusGraph. Uses CHECK (works even with -DNDEBUG);
 *          every mutating call is made outside the check.
 */

#include "CampusGraph.h"
#include <functional>
#include <iostream>
#include <sstream>
#include <vector>

static int failures = 0;

#define CHECK(cond) do { if (!(cond)) { ++failures; \
    std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while (0)

typedef std::vector<std::string> Path;

// run a function and grab whatever it prints to cout
static std::string capture(const std::function<void()>& fn) {
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    fn();
    std::cout.rdbuf(old);
    return out.str();
}

static bool has(const std::string& s, const std::string& part) { return s.find(part) != std::string::npos; }

int main() {
    // ---- Empty graph ----
    CampusGraph empty;
    CHECK(capture([&]{ empty.displayGraph(); }).empty()); // nothing to print yet
    CHECK(has(capture([&]{ empty.connectivityReport(); }), "Connected groups: 0"));
    CHECK(has(capture([&]{ empty.BFS("X"); }), "Building not found"));

    // ---- Build graph (names are added in a shuffled order on purpose) ----
    CampusGraph g;
    CHECK(g.addBuilding("Union"));
    CHECK(g.addBuilding("Library"));
    CHECK(g.addBuilding("Science"));
    CHECK(g.addBuilding("Dorm"));
    CHECK(!g.addBuilding("Library"));  // already there
    CHECK(!g.addBuilding(""));         // empty name
    CHECK(g.addBuilding("Gym"));       // isolated for now

    CHECK(g.addConnection("Union", "Library"));
    CHECK(g.addConnection("Library", "Science"));
    CHECK(!g.addConnection("Union", "Library"));  // already connected
    CHECK(!g.addConnection("Library", "Library")); // a building can't link to itself
    CHECK(!g.addConnection("Library", "Unknown")); // one end doesn't exist
    CHECK(!g.addConnection("Nope", "Library"));

    // counts and degrees come from displayStats
    std::string stats = capture([&]{ g.displayStats(); });
    CHECK(has(stats, "Buildings: 5"));
    CHECK(has(stats, "Walkways: 2")); // each walkway counted once
    CHECK(has(stats, "Library degree: 2"));
    CHECK(has(stats, "Dorm degree: 0"));
    CHECK(!g.hasBuilding("Unknown"));
    CHECK(g.hasBuilding("Science"));

    // ---- Display: buildings come out alphabetically ----
    std::string shown = capture([&]{ g.displayGraph(); });
    CHECK(shown.find("Dorm") < shown.find("Library")); // alphabetical, not insertion order
    CHECK(has(shown, "Dorm: No connections"));
    CHECK(has(shown, "Library: Science Union")); // neighbors in alphabetical order

    // ---- BFS ----
    { std::string out = capture([&]{ g.BFS("Union"); });
      CHECK(has(out, "Union (distance 0)"));
      CHECK(has(out, "Library (distance 1)"));
      CHECK(has(out, "Science (distance 2)"));
      CHECK(has(out, "Reachable buildings: 3")); }
    { std::string out = capture([&]{ g.BFS("Gym"); }); // isolated start
      CHECK(has(out, "Gym (distance 0)"));
      CHECK(has(out, "Reachable buildings: 1")); }
    CHECK(has(capture([&]{ g.BFS("Mars"); }), "Building not found"));

    // ---- Shortest path (cycle gives two equal routes: length must be minimal) ----
    CampusGraph c;
    c.addBuilding("A"); c.addBuilding("B"); c.addBuilding("C"); c.addBuilding("D"); c.addBuilding("E");
    c.addConnection("A", "B"); c.addConnection("B", "D");
    c.addConnection("A", "C"); c.addConnection("C", "D");
    c.addConnection("D", "E"); c.addConnection("A", "E"); // shortcut A-E
    CHECK(c.shortestPath("A", "D").size() == 3);
    CHECK((c.shortestPath("A", "E") == Path{"A", "E"}));
    CHECK((c.shortestPath("A", "A") == Path{"A"}));
    CHECK(g.shortestPath("Union", "Science") == (Path{"Union", "Library", "Science"}));
    CHECK(g.shortestPath("Library", "Dorm").empty());
    CHECK(g.shortestPath("Library", "Unknown").empty());
    { std::string out = capture([&]{ g.displayShortestPath("Union", "Science"); });
      CHECK(has(out, "Union -> Library -> Science"));
      CHECK(has(out, "Distance: 2 walkways")); }
    CHECK(has(capture([&]{ g.displayShortestPath("Union", "Dorm"); }), "No path found"));
    CHECK(has(capture([&]{ g.displayShortestPath("Union", "Mars"); }), "Building not found"));

    // ---- Connectivity report ----
    std::string rep = capture([&]{ g.connectivityReport(); });
    CHECK(has(rep, "Connected groups: 3"));
    CHECK(has(rep, "Isolated buildings: 2"));
    CHECK(has(rep, "Highest degree: 2"));
    CHECK(has(rep, "Buildings with highest degree: Library"));

    // ---- Connectivity report tie ----
    CampusGraph tie;
    // tie = fully connected
    tie.addBuilding("X"); tie.addBuilding("Y");
    tie.addConnection("X", "Y");
    std::string rep2 = capture([&]{ tie.connectivityReport(); });
    CHECK(has(rep2, "Connected groups: 1"));
    CHECK(has(rep2, "Isolated buildings: 0"));
    CHECK(has(rep2, "Highest degree: 1"));
    CHECK(has(rep2, "Buildings with highest degree: X Y"));

    std::cout << (failures ? "TESTS FAILED\n" : "All tests passed.\n");
    return failures ? 1 : 0;
}
