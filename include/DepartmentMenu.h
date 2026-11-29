// DepartmentMenu.h
// Purpose: Menu handlers for the department features (add, search, hierarchy
//          display, preorder/postorder/level-order traversals, statistics). main.cpp only needs to call these;
//          all prompting, validation and output for departments lives here.
// Author: Rainier Velasco

#ifndef DEPARTMENT_MENU_H
#define DEPARTMENT_MENU_H

#include "DepartmentTree.h"

// Final menu option 9: prompts for a name (and a parent unless the tree is
// empty), then adds the department in memory only.
void HandleAddDepartment(DepartmentTree& tree);

// Final menu option 10: prompts for a name and shows its name, parent
// ("None" for the root), direct-child count and depth.
void HandleSearchDepartment(const DepartmentTree& tree);

// Final menu option 11: displays the hierarchy indented four spaces per depth.
void HandleDisplayHierarchy(const DepartmentTree& tree);

// Final menu option 12: displays the preorder sequence without indentation.
void HandlePreorderTraversal(const DepartmentTree& tree);

// Final menu option 13: displays the postorder sequence.
void HandlePostorderTraversal(const DepartmentTree& tree);

// Final menu option 14: displays the level-order sequence.
void HandleLevelOrderTraversal(const DepartmentTree& tree);

// Final menu option 15: displays total departments, leaf count and height
// (height shown as N/A for an empty tree).
void HandleDepartmentStatistics(const DepartmentTree& tree);

#endif // DEPARTMENT_MENU_H
