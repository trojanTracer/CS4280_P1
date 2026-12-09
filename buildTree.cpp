#include "buildTree.h"


/*
 *Inserts each node into the tree using recursion
 *Duplicate nodes are deleted and the existing node's linked list is expanded
 */
void insert(TreeNode*& nodePtr, TreeNode*& newNode, const string& nodeString) {
    //If tree or child doesn't exist (basecase)
    if (nodePtr == nullptr) {
        nodePtr = newNode;
        return;
    }

    //Filter down the tree
    if (newNode->key < nodePtr->key)
        insert(nodePtr->left, newNode, nodeString);
    else if (newNode->key > nodePtr->key)
        insert(nodePtr->right, newNode, nodeString);
    else {
        //Child already exists... Add to its linked list then delete the child
        list* nodeList = nodePtr->linkedListHead;

        //Find the end of the linked list and add new string
        while (nodeList->next != nullptr)
            nodeList = nodeList->next;
        nodeList->next = new list{nodeString, nullptr};

        delete newNode;
    }
}


/*
 *Takes a file as input, breaks file into strings delimited by spaces,
 *creates a newNode, then inserts the newNode onto the binary tree
 */
void buildTree(TreeNode* &rootPtr, FILE* file) {
    const int TAG_NUMBER = 0;
    string nodeString;
    int fileCharacter = fgetc(file);

    //Get strings until end of file
    while (fileCharacter != EOF) {
        while (fileCharacter != EOF && !isspace(fileCharacter)) {
            nodeString += static_cast<char>(fileCharacter);
            fileCharacter = fgetc(file);
        }

        //Create a new node for the tree and allocate its members
        TreeNode* newNode = new TreeNode();
        newNode->key = static_cast<int>(nodeString[TAG_NUMBER]);
        newNode->left = newNode->right = nullptr;
        newNode->linkedListHead = new list{nodeString, nullptr};

        //Insert new node into tree root
        insert(rootPtr, newNode, nodeString);

        //Reset variables
        nodeString.clear();
        fileCharacter = fgetc(file);
    }
}