#include <iostream>
#include <iomanip>
#include<cctype>
#include"HashTable.h"

using namespace std;

// constructor for create hashtable
HashTable::HashTable(int size){
    // checking the table has positive capacity
    if(size <=0){
        size = 10;

    }

    capacity = size;
    totalEntries = 0;
    collision = 0;

    table.resize(capacity); // empty bucktet

}

// converting facility ID to upercase.
string HashTable:: normalizeID(string id) const{
      for (int i = 0; i < id.length(); i++) {
        id[i] = toupper(static_cast<unsigned char>(id[i]));
    }
    return id;  
}

// checking id follors the format or not
bool HashTable::isValidID(string id) const {
    id = normalizeID(id);

    // ID must contain exactly 4 characters.
    if (id.length() != 4) {
        return false;
}
if (id[0]!= 'F'){
    return false;
}
// Remaining characters must be digits.
    for (int i = 1; i < 4; i++) {

        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }

    return true;

}

//calculate the bucket number using custom hashtable function
int HashTable::hashFunction(string id) const {

    id = normalizeID(id);

    unsigned long long hashValue = 0;

    // Calculate a hash value using each character.
    for (int i = 0; i < id.length(); i++) {

        hashValue = (hashValue * 31 + id[i]) % capacity;
    }

    return hashValue;
}

// Inserts a facility into the hash table.
bool HashTable::insert(Facility facility) {

    // Convert the facility ID to uppercase.
    string id = normalizeID(facility.getID());

    // Reject IDs that do not follow the required format.
    if (!isValidID(id)) {
        return false;
    }

    // Find the correct bucket.
    int index = hashFunction(id);

    // Check whether this ID already exists in the bucket.
    for (int i = 0; i < table[index].size(); i++) {

        if (table[index][i].getID() == id) {
            return false;
        }
    }

    // A collision occurs when the bucket already contains a facility.
    if (!table[index].empty()) {
        collision++;
    }

    // Create a facility using the normalized uppercase ID.
    Facility newFacility(
        id,
        facility.getName(),
        facility.getBuilding(),
        facility.getCategory()
    );

    // Add the facility to the bucket.
    table[index].push_back(newFacility);
    // Check if the category already exists.
    bool categoryExists = false;

    for (int i = 0; i < categoryOrder.size(); i++) {

    if (normalizeID(categoryOrder[i]) ==
        normalizeID(facility.getCategory())) {

        categoryExists = true;
        break;
         }
    }

    // Store the first accepted category spelling.
    if (!categoryExists) {
    categoryOrder.push_back(facility.getCategory());
    }

    // Increase the number of successfully inserted facilities.
    totalEntries++;

    return true;
}

// Searches for a facility using its ID.
Facility* HashTable::searchByID(string id) {

    // Normalize the search ID.
    id = normalizeID(id);

    // Reject invalid IDs.
    if (!isValidID(id)) {
        return nullptr;
    }

    // Find the correct bucket.
    int index = hashFunction(id);

    // Search for the ID inside the bucket.
    for (int i = 0; i < table[index].size(); i++) {

        if (table[index][i].getID() == id) {
            return &table[index][i];
        }
    }

    // Return nullptr if the facility is not found.
    return nullptr;
}

// this function is for search all facility by their name.
vector<Facility> HashTable::searchByName(string name) const {
 
    vector<Facility> results;
    name = normalizeID(name); // to convert the name to uppercase

    // visit every bucket in the hashTable.
    for(int i =0; i<capacity; i++){
        //for every facility inside bucket
        // Visit every facility inside the bucket.
        for (int j = 0; j < table[i].size(); j++) {
             // Compare names ignoring capitalization.
            if (normalizeID(table[i][j].getName()) == name) {

                // Store the matching facility.
                results.push_back(table[i][j]);
            }
        }

    }
    // Return all matching facilities.
    return results;

}

// Search for all facility bu their category.
vector<Facility> HashTable:: searchByCategory(string category) const{

    vector<Facility> results;
    category = normalizeID(category); // to convert the name to uppercase

    // for loop for visit every category
     for (int i = 0; i < capacity; i++) {

        // Visit every facility inside the bucket.
    for (int j = 0; j < table[i].size(); j++) {

            // Compare categories ignoring capitalization.
            if (normalizeID(table[i][j].getCategory()) == category) {

                // Store the matching facility.
                results.push_back(table[i][j]);
            }
        }
    }
     // Return all matching facilities.
    return results;

}

// Displays all facilities stored in the hash table.
void HashTable::displayAll() const {

    if (totalEntries == 0) {
        cout << "No facilities found.\n";
        return;
    }

    // Visit every bucket in the hash table.
    for (int i = 0; i < capacity; i++) {

        // Display every facility inside the current bucket.
        for (int j = 0; j < table[i].size(); j++) {

            table[i][j].display();
            cout << endl;
        }
    }
}


// Returns the total number of successfully inserted facilities.
int HashTable::getTotalEntries() const {
    return totalEntries;
}

// Returns the number of collisions.
int HashTable::getCollisions() const {
    return collision;
}

// Returns the total number of buckets.
int HashTable::getCapacity() const {
    return capacity;
}

// Display facility conunts and percentage by category
void HashTable::displayCategoryReport() const {
      cout << "\nFacility Category Report" << endl;

       // Check if the hash table is empty.
    if (totalEntries == 0) {
        cout << "No facilities available." << endl;
        cout << "Total facilities: 0" << endl;
        return;
    }

    // Visit every distinct category.
    for (int i = 0; i < categoryOrder.size(); i++) {

        int count = 0;

        // Visit every bucket.
        for (int j = 0; j < capacity; j++) {

            // Visit every facility inside the bucket.
            for (int k = 0; k < table[j].size(); k++) {

                // Compare categories ignoring capitalization.
                if (normalizeID(table[j][k].getCategory()) ==
                    normalizeID(categoryOrder[i])) {

                    count++;
                }
            }
        }

        // Calculate the percentage of facilities.
        double percentage = (count * 100.0) / totalEntries;

        // Display category, count and percentage.
        cout << categoryOrder[i] << ": "
             << count << " facilities ("
             << fixed << setprecision(1)
             << percentage << "%)" << endl;
    }

    cout << "\nTotal facilities: " << totalEntries << endl;

}
