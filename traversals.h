#ifndef TRAVERSALS_H
#define TRAVERSALS_H
#include "node.h"


//GLOBAL variables
const int BINARY_TREE_ROOT_NUMBER = 0;


void traversePreOrder(const TreeNode*, int, FILE*);
void traverseLevelOrder(const TreeNode*, int, FILE*);
void traversePostOrder(const TreeNode*, int, FILE*);


#endif //TRAVERSALS_H