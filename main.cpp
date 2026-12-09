#include <fstream>
#include "buildTree.h"
#include "traversals.h"


//Function Prototypes
bool validateInputData(FILE*);
void destroyTree(const TreeNode*);
void stripExtraWhitespace(FILE*, FILE*);
bool goodFile(FILE*);


int main(int argc, char* argv[]) {
    const int COMMAND_LINE_CHECK = 2;
    const int COMMAND_LINE_ARGUMENT_ACCESS = 1;
    string outputFileName, defaultFileName = "out";
    TreeNode* root = nullptr;
    ifstream inputFile;
    int inputCharacter;
    FILE * filePtr = nullptr;


    /*
     *  Process the command line arguments
     */
    //Only one argument provided
    if (argc < COMMAND_LINE_CHECK) {
        //Create a temporary file to put all text from keyboard or file into it
        ofstream outputFile;
        outputFile.open(defaultFileName, ios::trunc);
        if (!outputFile.is_open()) {
            cout << defaultFileName << " couldn't be opened!" << endl;
            cout << "Terminating Program..." << endl;
            return 1;
        }


        while (true) {
            inputCharacter = fgetc(stdin);
            if (inputCharacter == EOF)
                break;
            outputFile << static_cast<char>(inputCharacter);
        }
        outputFile.close();
    }

    //Two arguments provided
    else if (argc == COMMAND_LINE_CHECK) {
        //Check if file from command line exists and can open
        defaultFileName = argv[COMMAND_LINE_ARGUMENT_ACCESS];
        inputFile.open(defaultFileName, ios::in);
        if (!inputFile.is_open()) {
            cout << defaultFileName << " couldn't be opened!" << endl;
            cout << "Usage2: ./P0 [fileName]" << endl << "Terminating Program..." << endl;
            return 1;
        }
        inputFile.close();
    }

    //Invocation error occurred
    else {
        cout << "Error: Improper usage!" << endl;
        cout << "Usage1: ./P0" << endl;
        cout << "Usage2: ./P0 [fileName]" << endl;
        cout << "Usage3: ./P0 < [fileName]" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }


    /*
    *   Validate the input data
    */
    cout << "Checking if data is valid...";
    filePtr = fopen(defaultFileName.c_str(), "r");
    if (!filePtr) {
        cout << defaultFileName << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    if (!validateInputData(filePtr)) {
        cout << "Terminating Program..." << endl;
        fclose(filePtr);
        return 1;
    }
    fclose(filePtr);


    /*
     *  Strip extra whitespace
     */
    cout << "Clearing extra whitespace" << endl << endl;
    FILE* inputPtr = fopen(defaultFileName.c_str(), "r");
    FILE* outputPtr = fopen("temporaryFile.txt", "w");
    if (!inputPtr) {
        cout << defaultFileName << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    if (!outputPtr) {
        cout << "temporaryFile.txt" << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    stripExtraWhitespace(inputPtr, outputPtr);
    fclose(outputPtr);
    fclose(inputPtr);


    /*
     *  Create a binary tree
     */
    filePtr = fopen("temporaryFile.txt", "r");
    if (!filePtr) {
        cout << "temporaryFile.txt" << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    buildTree(root, filePtr);
    fclose(filePtr);


    /*
     *  Tree Traversals
     */
    //Pre order traversal
    outputFileName = defaultFileName + ".preorder";
    FILE* outputFile = fopen(outputFileName.c_str(), "w");
    if (!outputFile) {
        cout << outputFileName << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    cout << "creating file " << outputFileName << endl;
    fprintf(outputFile, "---Pre Order Traversal---\n");
    traversePreOrder(root, BINARY_TREE_ROOT_NUMBER, outputFile);
    fclose(outputFile);

    //Level order traversal
    outputFileName = defaultFileName + ".levelorder";
    outputFile = fopen(outputFileName.c_str(), "w");
    if (!outputFile) {
        cout << outputFileName << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    cout << "creating file " << outputFileName << endl;
    fprintf(outputFile, "---Level Order Traversal---\n");
    traverseLevelOrder(root, BINARY_TREE_ROOT_NUMBER, outputFile);
    fclose(outputFile);

    //Post order traversal
    outputFileName = defaultFileName + ".postorder";
    outputFile = fopen(outputFileName.c_str(), "w");
    if (!outputFile) {
        cout << outputFileName << " couldn't be opened!" << endl;
        cout << "Terminating Program..." << endl;
        return 1;
    }
    cout << "creating file " << outputFileName << endl;
    fprintf(outputFile, "---Post Order Traversal---\n");
    traversePostOrder(root, BINARY_TREE_ROOT_NUMBER, outputFile);
    fclose(outputFile);


    /*
     *  End of Program
     */
    cout << endl;
    destroyTree(root);
    return 0;
}


/*
 *  Checks an entire file for invalid characters.
 *  Characters can only be letters, numbers, or a special character of ASCII value [33 - 47]
 *  Returns true for valid and false for invalid input
 */
bool validateInputData(FILE* file) {
    int fileCharacter = fgetc(file);
    const int VALID_LOWER_BOUND = 33;
    const int VALID_UPPER_BOUND = 47;

    //Check if file is empty
    if (fileCharacter == EOF) {
        cout << "File is empty" << endl;
        return false;
    }

    while (true) {
        if (fileCharacter == EOF) {
            cout << "All characters are valid" << endl;
            return true;
        }
        if (!isalnum(fileCharacter))
            if (!isspace(fileCharacter))
                if (fileCharacter < VALID_LOWER_BOUND || fileCharacter > VALID_UPPER_BOUND) {
                    cout << "\'" << static_cast<char>(fileCharacter) << "\' is not a valid character!" << endl;
                    return false;
                }
        fileCharacter = fgetc(file);
    }
}


/*
 *  Recursively deletes an entire binary tree
 */
void destroyTree(const TreeNode* nodePtr) {
    if (!nodePtr)
        return;

    //Filter through each child node
    destroyTree(nodePtr->left);
    destroyTree(nodePtr->right);

    //Delete entire linked list of each node
    const list* nodeList = nodePtr->linkedListHead;
    while (nodeList) {
        const list* temp = nodeList;
        delete temp;
        nodeList = nodeList->next;
    }

    delete nodePtr;
}


/*
 *  Takes two files as input to move characters from input file to output
 *  ignoring arbitrary spaces, tabs, and new lines
 */
void stripExtraWhitespace(FILE* input, FILE* output) {
    int fileCharacter = fgetc(input);

    //Transfer all characters and single whitespaces only
    while (true) {
        if (isspace(fileCharacter) && fileCharacter != EOF) {
            //Skip extra whitespaces
            while (isspace(fileCharacter))
                fileCharacter = fgetc(input);

            //Transfer a single space
            fprintf(output, "%c", ' ');
        }
        //Return before transferring EOF character
        if (fileCharacter == EOF)
            return;

        //Transfer non-white space characters
        fprintf(output, "%c", fileCharacter);
        fileCharacter = fgetc(input);
    }
}