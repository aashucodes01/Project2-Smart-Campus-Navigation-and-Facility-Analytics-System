#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H
using namespace std;

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>



//Department name, node's parent, and vector of children (pointers)
struct DepartmentNode{
    string name;
    DepartmentNode* parent = nullptr;
    vector<DepartmentNode*> children;

};


// Builds tree based on the name|parent line in "departments.txt"
class DepartmentTree{
    public:
        vector<string> buildDept(const vector<pair<int, string>>& departments); //creates the main tree used for the "department.txt"

        const DepartmentNode* getRoot() const; //returns the head node (root), outputs null if none found
        size_t getSize() const; //returns # of nodes (departments) in the tree

        const DepartmentNode* findDepartmentName(const string& name) const; //finds department by name, return null if none found
        vector<const DepartmentNode*> searchDepartmentText(const string& name) const;   //finds department by keyword instead of name, null if none found

        //Tree's information (height, depth, children, etc...) + print 
        int getDepth(const string& name) const;
        int getHeight() const;
        int getNumChildren(const DepartmentNode* dNode) const;
        int getNumDescendants(const DepartmentNode* dNode) const;
        void print(const DepartmentNode* dNode) const;
        void displayHierarchy(const DepartmentNode* node, int level = 0) const;
        int getLeafCount() const;

        bool addDepartment(const string& name, const string& parentName);
        
        //Phase 2: Traversals
        vector<const DepartmentNode*> preOrder() const;
        vector<const DepartmentNode*> postOrder() const;
        vector<const DepartmentNode*> lvlOrder() const;

        void printSummary() const; //prints the summary of the tree (height, depth, children, etc...)

    
    private:
        DepartmentNode* findDepartmentNode(const string& name) const; // search every node made
        DepartmentNode* findAttachedNode(const string& name) const; // search every node attached to the root

        //Phase 2
        static int height(const DepartmentNode* dNode); //returns the height of the tree
        static void collect(const DepartmentNode* dNode, vector<const DepartmentNode*>& out); //collects the nodes in pre-order traversal
        static void collectPostOrder(const DepartmentNode* dNode, vector<const DepartmentNode*>& out);// collects the nodes in post-order traversal

        vector<unique_ptr<DepartmentNode>> owned_; //every node created
        vector<DepartmentNode*> attached_;  //nodes attached to the root
        DepartmentNode* root_ = nullptr;    //head node (root)
    };

        

#endif 
