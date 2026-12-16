//=============================================================================================
// Name        : SNHU CS 300 Project 2 - CSV Parser for Course info
// Author      : Alex Cochrane
// Description : CSV Parser and Dat structure with algorithms to display course information
//=============================================================================================

#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
#include <vector>
#include <sstream>
#include <cctype>
using namespace std;


//Structs for data handling and object instantiation
struct Course { //structure to hold the course information after parsing
    string courseNumber;
    string courseName;
    vector<string> coursePreq;
};

struct Node {//node struct for Binary Tree implementation
    Course course;
    Node* left;
    Node* right;

    Node() { //default constructor with no args
        left = nullptr;
        right = nullptr;
    }

    Node(Course newCourse) : Node() { //constructor delegation for constructing a node given parsed course
        course = newCourse;
    }
};


class binarySearchTree { //class for data members & methods for BST
private:
    void Destructor(Node* node); //placeholder for destructor method
public:
    Node* root; //main root node of tree, establishes ancestry
    binarySearchTree();
    virtual ~binarySearchTree();
    bool isEmpty() const;
    void Insert(Course newCourse); //node insertion
    void Search(const string& courseId) const; //searches for a specified course node
    void PrintCourse(Node* node); //prints course information
};

binarySearchTree::binarySearchTree() {
    root = nullptr; //default const - empty tree
};

//Destructor
binarySearchTree::~binarySearchTree() {
    Destructor(root);
    root = nullptr;
};

void binarySearchTree::Destructor(Node* node) {
    if (node != nullptr) { //node exists
        Destructor(node->left); //destroy left child
        Destructor(node->right); //destroy right child
        delete node; //remove root node
    }
};

bool binarySearchTree::isEmpty() const {
    return root == nullptr;
}

void binarySearchTree::Insert(Course newCourse) {
    Node* node = new Node(newCourse);
    if (root == nullptr) {
        root = node;
        return;
    }
    Node* currentNode = root;
    while (currentNode != nullptr) {
        if (node->course.courseNumber < currentNode->course.courseNumber) {
            if (currentNode->left == nullptr) {
                currentNode->left = node;
                return;
            }
            currentNode = currentNode->left;
        } else {
            if (currentNode->right == nullptr) {
                currentNode->right = node;
                return;
            }
            currentNode = currentNode->right;
        }
    }
}

void binarySearchTree::Search(const string& courseId) const {
    Node* currentNode = root;
    while (currentNode != nullptr) {
        if (currentNode->course.courseNumber == courseId) {
            cout << currentNode->course.courseNumber << ", " << currentNode->course.courseName << endl;
            cout << "Prerequisites: ";
            if (currentNode->course.coursePreq.empty()) {
                cout << "None" << endl;
            } else {
                for (size_t i = 0; i < currentNode->course.coursePreq.size(); ++i) {
                    cout << currentNode->course.coursePreq[i];
                    if (i + 1 < currentNode->course.coursePreq.size()) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
            return;
        }

        if (courseId < currentNode->course.courseNumber) {
            currentNode = currentNode->left;
        } else {
            currentNode = currentNode->right;
        }
    }
    cout << "Course " << courseId << " not located, please verify entry." << endl;
}

void binarySearchTree::PrintCourse(Node* node) {//recursively traverse and print tree nodes
    if (node == nullptr) {//empty - nothing to print
        return;
    }
    //checks left node, prints course num, course name, moves on
    PrintCourse(node->left);
    cout << node->course.courseNumber << ", ";
    cout << node->course.courseName << endl;
    PrintCourse(node->right);
};


void loadCourseInfo(string fileName, binarySearchTree* tree) {
    ifstream file(fileName);
    if (file.is_open()) {
        cout << "Loaded input file!" << endl;
        int num;
        string line;
        string word;

        while (getline(file, line)) {
            num = 0;
            Course course;
            stringstream str(line);

            while (num < 2) {
                getline(str, word, ',');
                if (num == 0) {
                    course.courseNumber = word;
                }
                else {
                    course.courseName = word;
                }
                num++;
            }
            tree->Insert(course); //add the parsed data as node into the tree
        }
    }
    else {
        cout << "Please check file name and location and try again!" << endl;
        return;
    }
}

void displayMenu() {
    //Display Menu to user for choice selection
    cout << "\nWelcome to the course planner." << endl << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit." << endl;
    cout << endl << "What would you like to do?" << endl;
};


int main() {
    binarySearchTree* tree = new binarySearchTree();
    string fileName;
    string courseChoice;
    int userChoice = 0;
    displayMenu();
    while (userChoice != 9) {
        cin >> userChoice;
        switch (userChoice) {
            case 1: //loads data strucutre
                cout << "====================================" << endl;
                cout << "Please enter the name of the file: " << endl;
                cout << "====================================" << endl;
                cin >> fileName;
                loadCourseInfo(fileName, tree);
                cout << "====================================" << endl;
                cout << "Loaded!" << endl;
                cout << "====================================" << endl;
                displayMenu();
                break;

            case 2:
                cout << endl;
                cout << "====================================" << endl;
                cout << "Course ID     |    Course Name" << endl;
                cout << "====================================" << endl;
                tree->PrintCourse(tree->root);
                cout << endl;
                displayMenu();
                break;

            case 3:
                cout << endl;
                cout << "====================================" << endl;
                cout << "Please input the course you wish to view: " << endl;
                cout << "====================================" << endl;
                cin >> courseChoice;
                cout << endl;

                std::transform(courseChoice.begin(), courseChoice.end(),courseChoice.begin(), ::toupper);
                tree->Search(courseChoice);
                cout << endl;
                displayMenu();
                break;

            case 9:
                cout << "Goodbye!" << endl;
                break;

            default: //if none of the above choices are input by user
                cout << "Invalid choice, please select from: 1,2,3,9" << endl << endl;
                break;
        }
    }
    delete tree;
    return 0;
}