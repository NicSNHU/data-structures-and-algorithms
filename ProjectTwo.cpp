//=================================================================================
//
//  Name  :  ProjectTwo.cpp
//  Author:  Nicholas Amaral
//  Description: CS 300 Project Two - ABCU Course Planner using Binary Search Tree
//
//
//=================================================================================


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

//Class to hold course information

class Course {
public:
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Node class for the Binary Search Tree

class Node {
public:
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Container that takes a Course
    Node(Course aCourse) {
        course = aCourse; 
        left = nullptr;
        right = nullptr;
    }
};

// Binary Search Tree class

class BinarySearchTree {
    private:
        Node* root;

        // Helper: recursively insert a course
        void insertNode(Node* node, Course course) {
            if (course.courseNumber < node->course.courseNumber) {
                if (node->left == nullptr) {
                    node->left = new Node(course);
                }
                else {
                    insertNode(node->left, course);
                }
            }
            else {
                if (node->right == nullptr) {
                    node->right = new Node(course);
                }
                else {
                    insertNode(node->right, course);
                }
            }

        }


        // Helper: in-order traversal (prints courses in alphanumeric order)
        void inOrder(Node* node) {
            if (node != nullptr) {
                inOrder(node->left);
                cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
                inOrder(node->right);
            }
        }

        // Helper: recursively search for a course
        Node* searchNode(Node* node, string courseNumber) {
            if (node == nullptr) {
                return nullptr;
            }
            if (node->course.courseNumber == courseNumber) {
                return node;
            }
            if (courseNumber < node->course.courseNumber) {
                return searchNode(node->left, courseNumber);
            }
            return searchNode(node->right, courseNumber);
        }


        // Helper: free all memory in the tree
        void destroyTree(Node* node) {
            if (node != nullptr) {
                destroyTree(node->left);
                destroyTree(node->right);
                delete node;
            }
        }


        public:

            // Constructor
            BinarySearchTree() {
                root = nullptr;
            }

            // Destructor
            ~BinarySearchTree() {
                destroyTree(root);
            }

            //Insert a course
            void Insert(Course course) {
                if (root == nullptr) {
                    root = new Node(course);
                }
                else {
                    insertNode(root, course);
                }
            }


            // Print the sorted course list 
            void PrintCourseList() {
                inOrder(root);
            }


            // Search for a course (case-insensitive)
            Course Search(string courseNumber) {
                // Convert to uppercase
                for (size_t i = 0; i < courseNumber.length(); ++i) {
                    courseNumber[i] = toupper(courseNumber[i]);
                }

                Node* found = searchNode(root, courseNumber);

                if (found != nullptr) {
                    return found->course;
                }

                Course empty;
                empty.courseNumber = "";
                return empty;
            }

            // Clear entire tree
            void Clear() {
                destroyTree(root);
                root = nullptr;
            }

            // Check if tree is empty

            bool isEmpty() {
                return root == nullptr;
            }
};

// Remove leading/trailing spaces from a string
string trim(string str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// Load courses from the CSV file into BST
bool loadCourses(string fileName, BinarySearchTree& bst) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Unable to open file \"" << fileName << "\"." << endl;
        return false;
    }

    // Clear previous data
    bst.Clear();

    string line;
    int count = 0;

    while (getline(file, line)) {
        // Skip completely empty lines
        if (trim(line).empty()) {
            continue;
        }

        // Split line by commas
        vector<string> tokens; 
        stringstream ss(line);
        string token;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // Need at least the course number and title
        if (tokens.size() < 2) {
            cout << "Error: A line is missing course number or title." << endl;
            file.close();
            bst.Clear();
            return false;
        }

        //Create the Course object
        Course course;
        course.courseNumber = tokens[0];

        // Convert course to uppercase

        for (size_t i = 0; i < course.courseNumber.length(); ++i) {
            course.courseNumber[i] = toupper(course.courseNumber[i]);
        }

        course.courseTitle = tokens[1];

        // Add prerequisites (skip empty ones)
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                string prereq = tokens[i];
                // Convert prereq to uppercase as well
                for (size_t j = 0; j < prereq.length(); ++j) {
                    prereq[j] = toupper(prereq[j]);
                }
                course.prerequisites.push_back(prereq);
            }
        }

        // Insert into the tree
        bst.Insert(course);
        count++;
    }

    file.close();

    if (count == 0) {
        cout << "Error: no courses loaded." << endl;
        return false;
    }

    cout << count << " courses loaded successfully." << endl;
    return true;

}

    // Display the menu
void displayMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
}

int main() {
    BinarySearchTree courses;
    bool dataLoaded = false;
    int choice = 0;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();
        cout << "What would you like to do? ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "Enter the file name containing course data: ";
                
                //Clear leftover characters from previous input
                cin.ignore(10000, '\n');

                // Read the entire line (including spaces)
                getline(cin, fileName);

                dataLoaded = loadCourses(fileName, courses);
                break;
            }

            case 2: {
                if (!dataLoaded || courses.isEmpty()) {
                    cout << "Please load the data first." << endl;
                }
                else {
                    cout << "Here is a sample schedule:" << endl << endl;
                    courses.PrintCourseList();
                }
                break;
            }

            case 3: {
                if (!dataLoaded || courses.isEmpty()) {
                    cout << "Please load the data first." << endl;
                }
                else {
                    cout << "What course do you want to know about? ";
                    cin >> courseNumber;

                    Course found = courses.Search(courseNumber);

                    if (found.courseNumber.empty()) {
                        cout << "Course " << courseNumber << " was not found." << endl;
                    }
                    else {
                        cout << found.courseNumber << ", " << found.courseTitle << endl;

                        if (found.prerequisites.empty()) {
                            cout << "Prerequisites: None" << endl;
                        }
                        else {
                            cout << "Prerequisites: " << endl;
                            for (size_t i = 0; i < found.prerequisites.size(); ++i) {
                                Course prereqCourse = courses.Search(found.prerequisites[i]);
                                if (!prereqCourse.courseNumber.empty()) {
                                    cout << prereqCourse.courseNumber << ", " << prereqCourse.courseTitle << endl;
                                } else {
                                    cout << found.prerequisites[i] << " (not found)" << endl;
                                }
                            }
                        }
                    }
                }
                break;
            }    

            case 9: 
                cout << "Thank you for using the course planner!" << endl;
                break;

            default:
                cout << choice << " is not a valid option." << endl;
                break;
        }
    }
    return 0;
}

