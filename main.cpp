#include <iostream>
#include<sstream>
#include <string>
#include<vector>
#include "Facility.h"
#include "HashTable.h"
#include "FileLoader.h"
#include "CampusGraph.h"
#include "DepartmentTree.h"

using namespace std;

// main function starts
int main(){
    // creating a hastable with 10 buckets
    HashTable facilityTable(10);

    // Load building names from the data folder.
    vector<string> buildings = loadBuildings("data/buildings.txt");
   // Create the campus graph.
    CampusGraph campusGraph;

    // create department tree
    DepartmentTree departmentTree;

    // Load departments from departments.txt
    loadDepartments("data/departments.txt", departmentTree);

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

   int choice = 0; // variable for choose
   string startBuilding; // for case 5
   string departName; // for case 6
   string parentName; // for case 6
   string departmentName; // for case 7
   string name; // for case 3
   string category; // for case 4

   //  starting do while loop.
   do{
    cout << endl;
    cout << "SMART CAMPUS NAVIGATION SYSTEM" << endl;
    cout << endl;
        cout << "1. View all facilities" << endl;
        cout << "2. Search facility by ID" << endl;
        cout << "3. Search facility by name"<< endl;
        cout << "4. Search facility by category"<< endl;
        cout << "5. View campus graph" << endl;
        cout << "6. Display graph counts and degrees" << endl;
        cout << "7. Find reachable buildings (BFS)" << endl;
        cout << "8. Find shortest path(BFS)"<< endl;
        cout << "9. Add department" << endl;
        cout << "10. Search department" << endl;
        cout << "11. Display department hierarchy" << endl;
        cout << "12. Preoder traversal" << endl;
        cout << "13. Postorder traversal" << endl;
        cout << "14. Level-order traversal" << endl;
        cout << "15. Department statistics" << endl;
        cout << "16. Facility category report" << endl;
        cout << "17. Graph conncectivity report" << endl;
        cout << "18. Exit" << endl;

        // prompting user input
       cout << "Enter your choice: ";
      
       string input;
        
      if(!getline(cin, input)){
        break;
      }
      
       stringstream ss(input);
        char extra;

        // Check invalid or blank menu input.
        if (!(ss >> choice) || (ss >> extra) ||
             choice < 1 || choice > 18) {

          cout << "Invalid choice. Try again." << endl;
             choice = 0;
         continue;
        }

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
                getline(cin, id);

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
            {
            cout << "Search facility by name" << endl;
            cout << "Enter Facility Name: ";
            getline(cin,name);

            // Check if the facility name is blank.
            if (name.find_first_not_of(" \t\r") == string::npos) {
            cout << "Facility name cannot be empty." << endl;
                break;
                }

            //Store all matching facilities.
            vector<Facility>results = facilityTable.searchByName(name);

             // Check if any facility was found.
            if (results.empty()) {
           cout << "No facilities found." << endl;
            }

              // Display all matching facilities.
          for (int i = 0; i < results.size(); i++) {
             results[i].display();
             cout << endl;
             }

             cout << "Total matches: " << results.size() << endl;
            
            break;
            }
            case 4:
            {
            cout << "Search facility by category" << endl;

            cout <<"Enter Facility Category: ";
            getline(cin, category);

             vector<Facility> results = facilityTable.searchByCategory(category); // stroe all matching facilities
    
             // Check if any facility was found.
             if (results.empty()) {
                cout << "No facilities found." << endl;
                 }

              // Display all matching facilities.
            for (int i = 0; i < results.size(); i++) {
                results[i].display();
                 cout << endl;
                 }

                 cout << "Total matches: " << results.size() << endl;
                }
            break;

            case 5:
            cout << "Campus graph:" << endl;
            // calling function to display all building and their connection
            campusGraph.displayGraph();
            
            break;

            case 6:
            cout << "Display graph counts and degree." << endl;

            // calling function to display building, walkway, and degree
            campusGraph.displayStats();
            break;

            case 7:
                cout << "Find reachable buildings(BFS)"<< endl;
                // declearing string variable
                
                // calling function here to ask user for starting building
                cout << "Enter Starting building name: ";
               
                getline(cin, startBuilding);

                // find all buildings which can be reach
                campusGraph.BFS(startBuilding);

                break;

            case 8:
            cout << "Find sortest path(BFS)"<< endl;
            {
                 string endBuilding; // declearing variable

                // Get starting building.
                 cout << "Enter starting building: ";
                 getline(cin, startBuilding); // user input

                 // validating the user input
                if (startBuilding.find_first_not_of(" \t\r") == string::npos) {
                cout << "Starting building cannot be empty." << endl;
                break;
                    }
                     // Get destination building.
                    cout << "Enter destination building: ";
                     getline(cin, endBuilding);

                     if (endBuilding.find_first_not_of(" \t\r") == string::npos) {
                       cout << "Destination building cannot be empty." << endl;
                      break;
                     }

                
            break;
                    }

                 case 9:
                cout << "Add department selected." << endl;
                {
                    // prompt to enter department name
                cout << "Enter Department Name: ";
                getline(cin, departName);

                // prompt to enter parent
                cout << "Enter Parent Department: ";
                getline(cin, parentName);

                // adding department to tree
                departmentTree.addDepartment(departName, parentName);
                
                break;
                }
                

                case 10:
                {
                cout << "Search department"<< endl;
                

                cout << "Enter Department Name: ";
               
                getline(cin, departmentName);

                // searching department by its name
                 const DepartmentNode* foundDepartment = departmentTree.findDepartmentName(departmentName);

                 if (foundDepartment != nullptr) {
                    cout << "Department Found: " << foundDepartment->name << endl;
                    }
                else {
                 cout << "Department not found." << endl;

                   }

                 break;
                    
                }

                 case 11:
                cout << "Display department hierarchy" << endl;
                // calling function to display the hierarchy
                departmentTree.displayHierarchy(departmentTree.getRoot());
                break;

                 case 12:
                {
                cout << "Preorder traversal selected." <<endl;
                // Check if the department tree is empty
                if (departmentTree.getRoot() == nullptr) {
                 cout << "No departments available." << endl;
                 }
                  else {
                // Display departments using preorder traversal
                   departmentTree.print(departmentTree.getRoot(), cout);
                 }

                 break;
                 }

                 case 13:
                 cout << "Postorder traversal" << endl;
                 break;

                 case 14:
                 cout << "Level-order traversal" <<endl;
                 break;

                 case 15:
                 cout << "Department statistics" << endl;
                 break;

                 case 16:
                 cout << "Facility category report" << endl;

                    // Display facility category report.
                     facilityTable.displayCategoryReport();
                 break;

                 case 17:
                 cout << "Graph Connectivity report" << endl;
                 break;

                case 18:
                cout << "Exiting program..." << endl;
                break;

                default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 18);

    return 0;

        
   }

