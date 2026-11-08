#include "DepartmentTree.h"
#include <algorithm>
#include <queue>
#include <cctype>
using namespace std;

//strEquals function, compares strings w/o being case specific (line 74)
static bool strEquals(const string& lhs, const string& rhs){
    return lhs.size() == rhs.size() && equal(lhs.begin(), lhs.end(), rhs.begin(),
        [](unsigned char a, unsigned char b){
            return tolower(a) == tolower(b);
        });
}

DepartmentNode* DepartmentTree::findDepartmentNode(const string& name) const{
    for (auto& node : owned_){
        if (node->name == name){
            return node.get();
        }
    }
    return nullptr;
}


int DepartmentTree::height(const DepartmentNode* dNode){
    int maxHeight = 0;
    for (auto* child : dNode->children){
        int childHeight = height(child);
        if (childHeight > maxHeight){
            maxHeight = childHeight;
        }
    }
    return maxHeight;
}

void DepartmentTree::collect(const DepartmentNode* dNode, vector<const DepartmentNode*>& out){
    out.push_back(dNode);
    for (auto* child : dNode->children) collect(child, out);
}

vector<string> DepartmentTree::buildDept(const vector<pair<int, string>>& departments){
    vector<string> output;
    vector<pair<int, pair<string, string>>> records; //stores dept ID, name, and parent name

    //PASS 1: creates all nodes 
    for (auto& [length, text] : departments){
        vector<string> f;
        size_t separator = text.find('|');
        if (separator == string::npos){
            f.push_back(text);
        }
        else {
            f.push_back(text.substr(0, separator));
            f.push_back(text.substr(separator + 1));
        }
        if (f.size() != 2 || f[0].empty() || f[1].empty()){
            output.push_back("ERROR: Invalid department record");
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
    for (auto& [length, record] : records){
        DepartmentNode* child  = findDepartmentNode(record.first);

            if (strEquals(record.second, "null")){ //strEquals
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

const DepartmentNode* DepartmentTree::findDepartmentName(const string& name) const{
    return findDepartmentNode(name);
}

vector<const DepartmentNode*> DepartmentTree::searchDepartmentText(const string& name) const{
    vector<const DepartmentNode*> results;
    for (auto& node : owned_){
        if (node->name.find(name) != string::npos){
            results.push_back(node.get());
        }
    }
    return results;
}




//Tree depth, height, children, descendants and print function
int DepartmentTree::getDepth(const string& name) const{
    const DepartmentNode* node = findDepartmentNode(name);
    if (!node) return -1;

    int depth = 0;
    while (node->parent){
        depth++;
        node = node->parent;
    }
    return depth;
}

int DepartmentTree::getHeight() const{
    if (!root_) return -1;
    auto nodeHeight = [](auto&& self, const DepartmentNode* node) -> int {
        int maxHeight = 0;
        for (auto* child : node->children){
            int childHeight = self(self, child);
            if (childHeight > maxHeight){
                maxHeight = childHeight;
            }
        }
        return maxHeight;
    };
    return nodeHeight(nodeHeight, root_);
}

int DepartmentTree::getNumChildren() const{
    if (!root_) return 0;
    return root_->children.size();
}

int DepartmentTree::getNumDescendants(const DepartmentNode* dNode) const{
    if (!dNode) return 0;
    int count = 0;
    for (auto* child : dNode->children){
        count += 1 + getNumDescendants(child);
    }
    return count;
}

void DepartmentTree::print(const DepartmentNode* dNode, ostream& os) const{
    if (!dNode) return;
    os << dNode->name << endl;
    for (auto* child : dNode->children){
        print(child, os);
    }
}
