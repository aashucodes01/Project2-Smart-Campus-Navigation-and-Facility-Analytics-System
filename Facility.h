#ifndef FACILITY_H
#define FACILITY_H

#include <string>
using namespace std;

// defining facility class to store information about one campus facility
class Facility{
    private:
    string facilityID;
    string facilityName;
    string building;
    string category;

 // end private class

public:

// initializing constructor for all facility information
Facility(string id, string name, string buildingName, string facilityCategory);

    // Getter functions return facility information.
    string getID() const;
    string getName() const;
    string getBuilding() const;
    string getCategory() const; 

    // Display the facility here
    void display() const;
};

#endif