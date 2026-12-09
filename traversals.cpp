#include "traversals.h"


/*
 *Takes the binary tree root, level number, and output file pointer as input
 *Traverses the binary tree in pre-order
 */
void traversePreOrder(const TreeNode* rootPtr, int level, FILE* file) {
    //No tree or child exists
    if (rootPtr == nullptr)
        return;

    //Print node information
    fprintf(file, "%*c%d %d: ", level * 4, ' ', level, static_cast<int>(rootPtr->key));

    //Print linked list of node
    const list* nodeList = rootPtr->linkedListHead;
    while (nodeList) {
        fprintf(file, "[%s] ", nodeList->str.c_str());
        nodeList = nodeList->next;
    }
    fprintf(file, "\n");

    //Filter through children
    traversePreOrder(rootPtr->left, level + 1, file);
    traversePreOrder(rootPtr->right, level + 1, file);
}


/*
 *Takes the binary tree root, level number, and output file pointer as input
 *Traverses the binary tree in level order
 */
void traverseLevelOrder(const TreeNode* rootPtr, int level, FILE* file) {
    //No tree or child exists
    if (rootPtr == nullptr) {
        return;
    }

    //Print level 0 information only
    if (level == BINARY_TREE_ROOT_NUMBER) {
        fprintf(file, "%*c%d %d: ", level * 4, ' ', level, static_cast<int>(rootPtr->key));

        const list* nodeList = rootPtr->linkedListHead;
        while (nodeList) {
            fprintf(file, "[%s] ", nodeList->str.c_str());
            nodeList = nodeList->next;
        }
        fprintf(file, "\n");
        level++;
    }

    //Print out the left and right children nodes
    if (rootPtr->left != nullptr) {
        const TreeNode* temp = rootPtr->left;
        fprintf(file, "%*c%d %d: ", level * 4, ' ', level, static_cast<int>(temp->key));

        const list* nodeList = temp->linkedListHead;
        while (nodeList) {
            fprintf(file, "[%s] ", nodeList->str.c_str());
            nodeList = nodeList->next;
        }
        fprintf(file, "\n");
    }

    if (rootPtr->right != nullptr) {
        const TreeNode* temp = rootPtr->right;
        fprintf(file, "%*c%d %d: ", level * 4, ' ', level, static_cast<int>(temp->key));

        const list* nodeList = temp->linkedListHead;
        while (nodeList) {
            fprintf(file, "[%s] ", nodeList->str.c_str());
            nodeList = nodeList->next;
        }
        fprintf(file, "\n");
    }

    //Filter through children
    traverseLevelOrder(rootPtr->left, level + 1, file);
    traverseLevelOrder(rootPtr->right, level + 1, file);
}


/*
 *Takes the binary tree root, level number, and output file pointer as input
 *Traverses the binary tree in post-order
 */
void traversePostOrder(const TreeNode* rootPtr, int level, FILE* file) {
    //No tree or child exists
    if (rootPtr == nullptr)
        return;

    //Filter through children
    traversePostOrder(rootPtr->left, level + 1, file);
    traversePostOrder(rootPtr->right, level + 1, file);

    //Print node information
    fprintf(file, "%*c%d %d: ", level * 4, ' ', level, static_cast<int>(rootPtr->key));

    //Print linked list of node
    const list* nodeList = rootPtr->linkedListHead;
    while (nodeList) {
        fprintf(file, "[%s] ", nodeList->str.c_str());
        nodeList = nodeList->next;
    }
    fprintf(file, "\n");
}