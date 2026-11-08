# Project2-Smart-Campus-Navigation-and-Facility-Analytics-System
This is a project 2
Eric Leon (ericleon@my.unt.edu)

Member 3 - Department General Tree

Files: DepartmentTree.h/.cpp

Responsibilities

Tree structures: Create the DepartmentNode structure and DepartmentTree class. Each department may have multiple child departments.

• Load departments: Build the hierarchy from departments.txt. The first valid department is the root and must have parent NONE; later departments must refer to a parent that has already been accepted.

Validation: Reject duplicate department names without regard to uppercase/lowercase and reject departments whose parent does not exist.

Add department: Allow the user to add a department from the menu. Require an existing parent unless the tree is empty. Menu-added departments do not need to be written back to departments.txt.

Search department: Search by name without regard to uppercase/lowercase and display its parent, number of children, and depth.

Display hierarchy: Display the full department hierarchy with indentation to show parent-child relationships.

Preorder traversal: Implement and display preorder traversal for Milestone 1.

Additional traversals: Implement postorder and level-order traversal for the Final version. Level- order traversal must use a queue.

Department statistics: For the Final version, calculate the total number of departments, number of leaf departments, and tree height. Handle an empty tree and a root-only tree correctly.

Testing: Test an empty tree, root-only tree, valid and invalid additions, duplicate names, searches, and all traversals.
This is for Campus navigation and facility analytics system
