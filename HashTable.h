#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <string>
#include "Facility.h"

using namespace std;

class HashTable{
    private:
    // eaach group of facilities stores in hashtable.
    vector <vector<Facility>> table;

    int capacity; // num of buckets
    int totalEntries; // num fo facilities that inserted
    int collision; // num of collision duiring insert process

    string normalizeID(string id) const; // this is for convert facility ID to uppercase.
    
    //checking ID follows the format or not
    bool isValidID(string id) const;

    // calculate bucket index
    int hashFunction(string id) const;

    // preserve the original spelling and order of the first accetped category
    vector<string> categoryOrder;


    public:

    // Searches facilities by name.
    vector<Facility> searchByName(string name) const;
    // Constructor creates the hash table with a given capacity.
    HashTable(int size = 10);

    // Inserts a facility into the hash table.
    bool insert(Facility facility);

    // Searches for a facility using its ID.
    Facility* searchByID(string id);

    // Searches facilities by category.
    vector<Facility> searchByCategory(string category) const;

    // Displays all facilities stored in the hash table.
    void displayAll() const;

    // Returns the total number of facilities.
    int getTotalEntries() const;

    // Returns the number of collisions.
    int getCollisions() const;

    // Returns the hash table capacity.
    int getCapacity() const;

    // Displays the number and percentage of facilities in each category.
    void displayCategoryReport() const; 

    

};

#endif