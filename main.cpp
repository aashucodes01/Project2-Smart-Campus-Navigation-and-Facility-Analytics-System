#include <iostream>
#include <string>

#include "Facility.h"
#include "HashTable.h"
#include "FileLoader.h"
#include "CampusGraph.h"
using namespace std;

// main function starts
int main(){
    // creating a hastable with 10 buckets
    HashTable facilityTable(10);

    // Load building names from the data folder.
    vector<string> buildings = loadBuildings("data/buildings.txt");
   // Create the campus graph.
    CampusGraph campusGraph;

    // Load buildings and connections into the graph.
    initializeCampusGraph(campusGraph, buildings);
  

    // Load facilities after buildings are available.
    loadFacilities("data/facilities.txt", buildings, facilityTable);
   
    // Display hashTable information:
    cout << endl;
    cout << "Hash Table Diagnostics" << endl;

    cout << "Hash Table Capacity: " << facilityTable.getCapacity() << endl;

    cout << "Total Facilities: " << facilityTable.getTotalEntries() << endl;

    cout << "Total Collisions: " << facilityTable.getCollisions() << endl;
    cout << endl;

   int choice; // variable for choose
   string startBuilding; // for case 5

   //  starting do while loop.
   do{
    cout << endl;
    cout << "SMART CAMPUS NAVIGATION SYSTEM" << endl;
    cout << endl;
        cout << "1. View all facilities" << endl;
        cout << "2. Search facility by ID" << endl;
        cout << "3. View campus graph" << endl;
        cout << "4. Display graph counts and degrees" << endl;
        cout << "5. Find reachable buildings (BFS)" << endl;
        cout << "6. Add department" << endl;
        cout << "7. Search department" << endl;
        cout << "8. Display department hierarchy" << endl;
        cout << "9. Run preorder traversal" << endl;
        cout << "10. Exit" << endl;

        // prompting user input 
        cout << "Enter your choice" << endl;
        cin >> choice;
        cout << endl;

        // adding switch case.
        switch(choice){
            case 1:
            cout << "View all facilities." << endl;
            // calling displayAll function
            facilityTable.displayAll();
            break;
            
            case  2:
            cout << "Search facility by ID." << endl;
            {
                string id;
                cout << "Enter facility ID: " ;
                cin >> id;

                Facility* foundFacility = facilityTable.searchByID(id);

                //searching for facility
                if(foundFacility != nullptr){
                    cout << "Facility Found" << endl;
                    cout << endl;
                    //display facility if found
                    foundFacility->display();
                    cout << endl;
                }
                else{
                    cout << "\nFacility not found." << endl;
                }

            }
            break;

            case 3:
            cout << "Campus graph:" << endl;
            // calling function to display all building and their connection
            campusGraph.displayGraph();
            
            break;

            case 4:
            cout << "Display graph counts and degree." << endl;

            // calling function to display building, walkway, and degree
            campusGraph.displayStats();
            break;

            case 5:
                cout << "Find reachable buildings(BFS)"<< endl;
                // declearing string variable
                
                // calling function here to ask user for starting building
                cout << "Enter Starting building name: ";
                cin >> ws; // removes the leftover newline from the menu input.
                getline(cin, startBuilding);

                // find all buildings which can be reach
                campusGraph.BFS(startBuilding);

                break;

            case 6:
                cout << "Add department selected." << endl;
                break;

            case 7:
                cout << "Search department selected."<< endl;
                break;

            case 8:
                cout << "Display department hierarchy selected." << endl;
                break;

            case 9:
                cout << "Preorder traversal selected." <<endl;
                break;

            case 10:
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 10);

    return 0;

        
   }

