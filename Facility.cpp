#include <iostream>
#include "Facility.h"

using namespace std;
// constructor to store information from facility
Facility::Facility(string id, string name, string buildingName, string facilityCategory){
   
    facilityID = id;
    facilityName = name;
    building = buildingName;
    category = facilityCategory;
}

// Returning the facility ID.
string Facility::getID()const {
    return facilityID;
}

// returning facility name.
string Facility::getName() const {
    return facilityName;
}

// returning the building name.
string Facility::getBuilding() const {
    return building;
}

// returning the facility category
string Facility::getCategory() const {
    return category;
}

// Displaying all information about the facility.
void Facility::display() const {

    cout << "Facility ID: " << facilityID << endl;
    cout << "Facility Name: " << facilityName << endl;
    cout << "Building: " << building << endl;
    cout << "Category: " << category << endl;
}