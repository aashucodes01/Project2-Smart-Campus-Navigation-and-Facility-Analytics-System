#include "DepartmentTree.h"
#include <algorithm>
#include <queue>
#include <cctype>
using namespace std;


//strEquals function, compares strings w/o being case specific
static bool strEquals(const string& lhs, const string& rhs){
    return lhs.size() == rhs.size() && equal(lhs.begin(), lhs.end(), rhs.begin(),
        [](unsigned char a, unsigned char b){
            return tolower(a) == tolower(b);
        });
}

//quick lowercase function
static string toLower(string str){
    for (char& c : str){
        c = tolower(c);
    }
    return str;
}


//Find a department by its name.
DepartmentNode* DepartmentTree::findDepartmentNode(const string& name) const{
    for (auto& node : owned_){
        if (node->name == name){
            return node.get();
        }
    }
    return nullptr;
}


vector<string> DepartmentTree::buildDept(const vector<pair<int, string>>& departments){
    vector<string> output;
    vector<pair<int, pair<string, string>>> records; //stores dept ID, name, and parent name

    //PASS 1: creates all nodes 
    for (const auto& department : departments){
        int length = department.first;
        string text = department.second;
        vector<string> f;
        size_t separator = text.find('|');
        if (separator == string::npos){
            f.push_back(text);
        }
        else {
            f.push_back(text.substr(0, separator));
            f.push_back(text.substr(separator + 1));
        }
        if (f.size() != 2 || f[0].empty() || f[1].empty()|| f[1].find('|') !=string::npos){
            output.push_back("Line " + to_string(length) + "ERROR: Invalid department record");
            continue;
        }

        if (findDepartmentNode(f[0])){
            output.push_back("ERROR: Duplicate department name.");
            continue;
        }

        auto node = make_unique<DepartmentNode>();
        node->name = f[0];
        records.push_back({length, {f[0], f[1]}});
        owned_.push_back(move(node));
    }

    //PASS 2: link children to parents
    for (auto& department : records){
        int length = department.first;
        pair<string, string> record = department.second;

        DepartmentNode* child  = findDepartmentNode(record.first);

            if (strEquals(record.second, "NONE")){ //strEquals
             if (root_){
                output.push_back("ERROR: Multiple root nodes found.");
             } 
            
             else {
                root_ = child;
            }
            continue;
        }

        DepartmentNode* parent = findDepartmentNode(record.second);
        if (!parent){
            output.push_back("ERROR: Parent department not found.");
            continue;
        }
        if (parent == child){
            output.push_back("ERROR: Department cannot be its own parent.");
            continue;
        }
        child->parent = parent;
        parent->children.push_back(child);

    }

//Keeps nodes reachable from the root in a seprate vector(a)
if (root_){
    queue<DepartmentNode*> a;
    a.push(root_);
    while (!a.empty()){
        DepartmentNode* node = a.front();
        a.pop();
        attached_.push_back(node);
        for (auto* child : node->children){
            a.push(child);
        }
    }
}
return output;
}


const DepartmentNode* DepartmentTree::getRoot() const{
    return root_;
}

size_t DepartmentTree::getSize() const{
    return owned_.size();
}

const DepartmentNode* DepartmentTree::findDepartmentName(const string& name) const{
    return findDepartmentNode(name);
}

//Searches the departments for a keyword in the names (not case sensitive)
vector<const DepartmentNode*> DepartmentTree::searchDepartmentText(const string& name) const{
    vector<const DepartmentNode*> results;
    string lowerName = toLower(name);
    for (const auto& node : owned_){
        if (toLower(node->name).find(lowerName) != string::npos){
            results.push_back(node.get());
        }
    }
    return results;
}

//TREE INFORMATION------------------------------------------------------------------------------------
//Level of a dept in the tree
int DepartmentTree::getDepth(const string& name) const{
    const DepartmentNode* node = findDepartmentNode(name);
    if (!node){
        return -1;
    }
    int depth = 0;
    while (node->parent){
        depth++;
        node = node->parent;
    }
    return depth;
}

//Height of the tree
int DepartmentTree::height(const DepartmentNode* dNode){
    if (!dNode){
        return -1;
    }
    int maxChildHeight = 0;
    for (const auto* child : dNode->children){
        maxChildHeight = max(maxChildHeight, height(child));
    }
    return 1 + maxChildHeight;
}

int DepartmentTree::getHeight() const{
    if(!root_){
        cout << "Empty Tree, no height." << endl;
        return -1;
    }
    
    return height(root_);
}

int DepartmentTree::getNumChildren(const DepartmentNode* dNode) const{
    if (!dNode){
        return -1;
    }
    return dNode->children.size();
}

int DepartmentTree::getLeafCount() const{
    int leafCount = 0;

    if (!root_){
        return 0;
    }

    queue<const DepartmentNode*> qLeaf;
    qLeaf.push(root_);
    while (!qLeaf.empty()){
        const DepartmentNode* current = qLeaf.front();
        qLeaf.pop();
        if (current->children.empty()){
            leafCount++;
        }
        for (const auto* child : current->children){
            qLeaf.push(child);
        }
    }
    return leafCount;
}

int DepartmentTree::getNumChildren(const DepartmentNode* dNode) const{
    if (!dNode){
        return -1;
    }
    return dNode->children.size();
}

int DepartmentTree::getNumDescendants(const DepartmentNode* dNode) const{
    if (!dNode){
        return -1;
    }
    int count = 0;
    queue<const DepartmentNode*> qDescendants;
    qDescendants.push(dNode);
    while (!qDescendants.empty()){
        const DepartmentNode* current = qDescendants.front();
        qDescendants.pop();
        for (const auto* child : current->children){
            count++;
            qDescendants.push(child);
        }
    }
    return count;
}

void DepartmentTree::print(const DepartmentNode* dNode) const{
    if (!dNode) return;
    cout << dNode->name << endl;
    for (auto* child : dNode->children){
        print(child);
    }
}

void DepartmentTree::displayHierarchy(const DepartmentNode* node, int level) const{
    if(node == nullptr){
        return;
    }

    // this is for lindent each child based on its level
    for (int i = 0; i < level; i++) {
        cout << "    ";
    }

    cout << node ->name << endl;

    // display all children recursively.
    for(auto* child :  node ->children){
        displayHierarchy(child, level +1);
    }
}

// adding a new department 
bool DepartmentTree:: addDepartment(const string& name, const string& parentName){
    // Checking the department name is empty
    if (name.empty()) {
        cout << "Department name cannot be empty." << endl;
        return false;
    }
    // Checking tthe department already exists
    if (findDepartmentNode(name) != nullptr) {
        cout << "Department already exists." << endl;
        return false;
    }

    DepartmentNode* parent = nullptr;

    // checking what user want to create
     if (strEquals(parentName, "NONE")) {

        if (root_ != nullptr) {
            cout << "Root department already exists." << endl;
            return false;
        }
    }
    else {
        // Find the parent department
        parent = findDepartmentNode(parentName);

        if (parent == nullptr) {
            cout << "Parent department not found." << endl;
            return false;
        }
    }
     // Create a new department
    auto newNode = make_unique<DepartmentNode>();
    newNode->name = name;
    newNode->parent = parent;

    DepartmentNode* node = newNode.get();
    
     // Store the new department
    owned_.push_back(move(newNode));

    // Connect department to its parent
    if (parent == nullptr) {
        root_ = node;
    }
    else {
        parent->children.push_back(node);
    }

    attached_.push_back(node);

    cout << "Department added successfully." << endl;
    return true;

}

//Phase 2-----------------------------------------------------------------------------------------------

DepartmentNode* DepartmentTree::findAttachedNode(const string& name) const{
    for (auto* node : attached_){
        if (node->name == name){
            return node;
        }
    }
    return nullptr;
}


/// Collect, pre, post, and lvl order traversals--------------------
void DepartmentTree::collect(const DepartmentNode* dNode, vector<const DepartmentNode*>& out){
    if (!dNode) return;
    out.push_back(dNode);
    for (auto* child : dNode->children){
        collect(child, out);
    }
}

void DepartmentTree::collectPostOrder(const DepartmentNode* dNode, vector<const DepartmentNode*>& out){
    if (!dNode) return;
    for (auto* child : dNode->children){
        collectPostOrder(child, out);
    }
    out.push_back(dNode);
}


vector<const DepartmentNode*> DepartmentTree::preOrder() const{
    vector<const DepartmentNode*> out;
 
    if(root_){
       collect(root_, out);
    }
    return out;
}

vector<const DepartmentNode*> DepartmentTree::postOrder() const{
    vector<const DepartmentNode*> out;
    if (root_){
        collectPostOrder(root_, out);
    }
    return out;
}

vector<const DepartmentNode*> DepartmentTree::lvlOrder() const{
    vector<const DepartmentNode*> out;
    if (!root_){
        return out;
    }

    queue<const DepartmentNode*> lvlQueue;
    lvlQueue.push(root_);

    while(!lvlQueue.empty()){
        const DepartmentNode* current = lvlQueue.front();
        lvlQueue.pop();
        out.push_back(current);

        for (const auto* child : current->children){
            lvlQueue.push(child);
        }
    }
    return out;
}


///Tree summary functions---------------------------------------------
void DepartmentTree::printSummary() const{
    cout << "--Tree Summary--" << endl;
    cout << "Root: " << (root_ ? root_->name : "None") << endl;
    cout << "Total Departments: " << getSize() << endl;
    cout << "Height: " << getHeight() << endl;
}