#ifndef NODE_H
#define NODE_H


#include <iostream>
using namespace std;


//Nodal linked list
struct list {
    string str;
    list* next;
};


//Binary tree nodes
struct TreeNode {
    int key;                //First character of each string
    TreeNode* left;         //Left child
    TreeNode* right;        //Right Child
    list* linkedListHead;   //Pointer to linked list
};


#endif //NODE_H