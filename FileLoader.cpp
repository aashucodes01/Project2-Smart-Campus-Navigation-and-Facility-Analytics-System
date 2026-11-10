#include <iostream>
#include <fstream>
#include <sstream>
#include "FileLoader.h"

using namespace std;

// this trim function is for remove extra space
string trim(string text ){
    size_t start = text.find_first_not_of(" \t\r\n");
    if(start == string::npos){
        return "";

    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start +1);

};

// this function is for building names from building.txt
vector<string> loadBuildings(string filename) {

    vector<string> buildings;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Could not open, Try again " << filename << endl;
        return buildings;
    }

    string line;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    while (getline(file, line)) {

        lineNumber++;
        line = trim(line);

        // Skip blank lines and comment lines.
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // declearing duplicate variable
        bool duplicate = false;
        for (int i = 1; i < buildings.size(); i++){
            if(buildings[i]== line){
                duplicate = true;
                break;
            }
        }
        // rejects duplicate files
        if (duplicate){
            cout << "Rejected " << ", Line " << line << " Duplicate building name. " << endl;
            rejected++;
            continue;
        }
        // Store the building name.
        buildings.push_back(line);
        accepted++;
    }

    file.close();

    cout << endl;
    cout << "Building file summary:" << endl;
    cout << "Accepted: " << accepted << endl;
    cout << "Rejected: " << rejected << endl;

    return buildings;
}

// this is the function is for load ficilities from facalitiess.txt in hastable
void loadFacilities(string filename, vector<string> buildings, HashTable &facilityTable){
     ifstream file(filename);

    // Check whether the file opened successfully.
    if (!file.is_open()) {
        cout << " Could not open, Try again " << filename << endl;
        return;
    }

    string line;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    // Read the file one line at a time.
    while (getline(file, line)) {

        lineNumber++;
        line = trim(line);

        // Skip blank lines and comment lines.
        if (line.empty() || line[0] == '#') {
            continue;
        }

        string id, name, building, category;
        stringstream ss(line);

        // Separate the four fields using the | delimiter.
        if (!getline(ss, id, '|') || !getline(ss, name, '|') || !getline(ss, building, '|') || !getline(ss, category, '|')) {

            cout << "Rejected " << filename  << ", line " << lineNumber << ": Invalid format." << endl;

            rejected++;
            continue;
        }

        // reject records if more than four fields
        string extraField;

        if(getline(ss, extraField, '|')){
             cout << "Rejected " << filename << ", line "<< lineNumber << " because of too many fields." << endl; 

            rejected++;
            continue;
        }

        // Remove extra spaces from each field.
        id = trim(id);
        name = trim(name);
        building = trim(building);
        category = trim(category);

        // Check that all four fields contain information.
        if (id.empty() || name.empty() ||
            building.empty() || category.empty()) {

            cout << "Rejected " << filename
                 << ", line " << lineNumber
                 << ": Empty field." << endl;

            rejected++;
            continue;
        }

        // Check whether the building exists in buildings.txt.
        bool buildingFound = false;

        for (int i = 0; i < buildings.size(); i++) {

            if (buildings[i] == building) {
                buildingFound = true;
                break;
            }
        }

        // Reject the facility if its building does not exist.
        if (!buildingFound) {

            cout << "Rejected " << filename
                 << ", line " << lineNumber
                 << ": Building does not exist." << endl;

            rejected++;
            continue;
        }

        // Create a Facility object using the file information.
        Facility facility(id, name, building, category);

        // Insert the facility into the custom hash table.
        if (facilityTable.insert(facility)) {
            accepted++;
        }
        else {

            cout << "Rejected " << filename
                 << ", line " << lineNumber
                 << ": Invalid or duplicate facility ID." << endl;

            rejected++;
        }
    }

    file.close();

    // Display the facility loading summary.
    cout << "\nFacility file summary:" << endl;
    cout << "Accepted: " << accepted << endl;
    cout << "Rejected: " << rejected << endl;
}

// load connection from connection.txt into the campus graph
void loadConnections(string filename, CampusGraph &campusGraph){
    ifstream file(filename);
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    // check whether the file open or not
    if(!file.is_open()){
        cout << "Error: Couldn't open file " << filename<< endl;
        cout << "Accepted: 0" << endl;
        cout << "Reject: 0" << endl;
        return;
    }
    string line;

    // Reading files line by line
    while(getline(file,line)){
        lineNumber++;
        line = trim(line);

        // ignoring blank lines
        if(line.empty() || line[0]=='#'){
            continue;

        }

         string from, to;
        stringstream ss(line);

        //it will  read two building names separated by |
        if (!getline(ss, from, '|') ||
            !getline(ss, to, '|')) {
                cout << "Rejected " << ", line " << lineNumber << "Invalid format" << endl;
                rejected++;
                continue;
            }

        // it will reject extra fields
        string extraField;
        if (getline(ss, extraField, '|')){
            cout << "Rejected " << filename << ", line " << lineNumber << ": Too many field." << endl;
            rejected++;
            continue;

        }    
        // remove extra spaces
        from = trim(from);
        to = trim(to);

        // checking for empty building names
        if(from.empty() || to.empty()){
            cout << "Rejected  " << " line " << lineNumber << "Empty building name." << endl;
            rejected++;
            continue;

        }

        // checking building exist
        if (!campusGraph.hasBuilding(from) || !campusGraph.hasBuilding(to)){
            cout << "Rejected " << lineNumber << " Building doesnt exist " << endl;
            rejected++;
            continue;
        }

        // this will reject duplicate files
        if(campusGraph.addConnection(from, to)){
            accepted++;

        }
        else{
             cout << "Rejected " << lineNumber << " Duplicate file  " << endl;
             rejected++;
        }

    }
    file.close();

    // Display connection loading summary
    cout << endl;
    cout << "Connections files summary " << endl;
    cout << "Accepted: " << accepted << endl;
    cout << "Rejected: " << rejected << endl;   

}

// adding accept building and load connection into the graph
void initializeCampusGraph(CampusGraph &campusGraph, const vector<string>& buildings){
     // Add buildings to the graph.
    for (int i = 0; i < buildings.size(); i++) {
        campusGraph.addBuilding(buildings[i]);
    }

    // load walkway
    loadConnections("data/connections.txt", campusGraph);
}

// load departments using detarment.txt
void loadDepartments(string filename, DepartmentTree & departmentTree){
    ifstream file(filename);

    // checking the file is open or not
    if(!file.is_open()){
        cout << "Error: Couldn't open " << filename << endl;
        return;
    }
    vector<pair<int, string>> departments;
    string line;
    int lineNumber = 0;
    int rejected = 0;  

    // Reading the files 
    while (getline(file, line))
    {
        lineNumber++;
    
    line = trim(line); // removing lines

    if(line.empty() || line[0]  == '#'){
        continue;
    }

    // checking line separator
    size_t separator = line.find('|');

    if(separator == string::npos || line.find('|', separator+1) != string::npos){
        cout << "Warning " << filename << "invalid department format "<< endl;
        rejected++;
        continue;
    }
     // Separate department name and parent name.
     string name = trim(line.substr(0, separator));
    string parent = trim(line.substr(separator + 1));

     if (name.empty() || parent.empty()) {
         cout << "WARNING " << filename << ": Empty department or parent name." << endl;

            rejected++;
            continue;
        }
    // Store the validated record.
    departments.push_back({lineNumber, name + "|" + parent});


}
file.close();

// build department tree
vector<string> errors = departmentTree.buildDept(departments);

// Display errors 
for (const string& error : errors){
    cout << "warning " << filename << "error " << error << endl;
}
rejected += errors.size();

cout << "Department loading summary " << departments.size() - errors.size() << " accepted, " << rejected << " rejected." << endl;

}