#ifndef FILELOADER_H
#define FILELOADER_H

#include <string>
#include <vector>
#include "HashTable.h"
#include "CampusGraph.h"
#include "DepartmentTree.h"

using namespace std;

// Removes extra spaces from a string.
string trim(string text);

// Loads building names from buildings.txt.
vector<string> loadBuildings(string filename);

// Loads valid facilities into the hash table.
void loadFacilities(string filename, vector<string> buildings, HashTable &facilityTable);

// loads connections
void loadConnections(string filename, CampusGraph &CampusGraph);

void initializeCampusGraph(CampusGraph &campusGraph, const vector<string>& buildings);

// i it will load departments to the tree
void loadDepartments(string filename, DepartmentTree &departmentTree);
#endif