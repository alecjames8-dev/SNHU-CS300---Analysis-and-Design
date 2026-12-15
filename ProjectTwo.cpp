//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Alec Vokral
// Description : ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

//============================================================================
// Course Structure
//============================================================================

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {
        courseNumber = "";
        courseTitle = "";
    }
};

//============================================================================
// BST Node Structure
//============================================================================

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node() {
        left = nullptr;
        right = nullptr;
    }

    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

//============================================================================
// Binary Search Tree Class
//============================================================================

class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();

    void Insert(Course course);
    void InOrder();
    Course Search(string courseNumber);
};

//============================================================================
// Constructor
//============================================================================

BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

//============================================================================
// Destructor
//============================================================================

BinarySearchTree::~BinarySearchTree() {
    // Simple implementation
}

//============================================================================
// Insert
//============================================================================

void BinarySearchTree::Insert(Course course) {

    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

//============================================================================
// Add Node Recursively
//============================================================================

void BinarySearchTree::addNode(Node* node, Course course) {

    if (course.courseNumber < node->course.courseNumber) {

        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    else {

        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

//============================================================================
// Search
//============================================================================

Course BinarySearchTree::Search(string courseNumber) {

    Node* current = root;

    while (current != nullptr) {

        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }

        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    Course course;
    return course;
}

//============================================================================
// Print Course List
//============================================================================

void BinarySearchTree::InOrder() {
    inOrder(root);
}

void BinarySearchTree::inOrder(Node* node) {

    if (node != nullptr) {

        inOrder(node->left);

        cout << node->course.courseNumber
             << ", "
             << node->course.courseTitle
             << endl;

        inOrder(node->right);
    }
}

//============================================================================
// Load Courses
//============================================================================

void loadCourses(string fileName, BinarySearchTree* bst) {

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: File not found." << endl;
        return;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        vector<string> tokens;
        string token;

        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 2) {
            continue;
        }

        Course course;
        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        for (unsigned int i = 2; i < tokens.size(); i++) {
            course.prerequisites.push_back(tokens[i]);
        }

        bst->Insert(course);
    }

    file.close();

    cout << "Courses loaded successfully." << endl;
}

//============================================================================
// Display Course Details
//============================================================================

void displayCourse(Course course) {

    cout << endl;
    cout << course.courseNumber
         << ", "
         << course.courseTitle
         << endl;

    if (course.prerequisites.size() == 0) {
        cout << "Prerequisites: None" << endl;
    }
    else {

        cout << "Prerequisites: ";

        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {

            cout << course.prerequisites[i];

            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }

        cout << endl;
    }

    cout << endl;
}

//============================================================================
// Main
//============================================================================

int main() {

    BinarySearchTree* bst = new BinarySearchTree();

    int choice = 0;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        cout << endl;
        cout << "  1. Load Data Structure" << endl;
        cout << "  2. Print Course List" << endl;
        cout << "  3. Print Course" << endl;
        cout << "  9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        switch (choice) {

        case 1:

            cout << "Enter file name: ";
            getline(cin >> ws, fileName);

            loadCourses(fileName, bst);

            break;

        case 2:

            cout << endl;
            cout << "Here is a sample schedule:" << endl;
            cout << endl;

            bst->InOrder();

            break;

        case 3:

            cout << "What course do you want to know about? ";
            cin >> courseNumber;

            transform(courseNumber.begin(),
                      courseNumber.end(),
                      courseNumber.begin(),
                      ::toupper);

            {
                Course course = bst->Search(courseNumber);

                if (course.courseNumber.empty()) {
                    cout << "Course not found." << endl;
                }
                else {
                    displayCourse(course);
                }
            }

            break;

        case 9:

            cout << "Thank you for using the course planner!" << endl;

            break;

        default:

            cout << choice
                 << " is not a valid option."
                 << endl;
        }
    }

    delete bst;

    return 0;
}