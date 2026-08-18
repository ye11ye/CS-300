#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store course information
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;

    Course() {
        courseNumber = "";
        courseTitle = "";
    }
};
// Node structure for the Binary Search Tree
struct TreeNode {
    Course course;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Binary Search Tree class
class BinarySearchTree {

private:
    TreeNode* root;

    void addNode(TreeNode* currentNode, TreeNode* newNode) {
        if (newNode->course.courseNumber < currentNode->course.courseNumber) {

            if (currentNode->left == nullptr) {
                currentNode->left = newNode;
            }
            else {
                addNode(currentNode->left, newNode);
            }
        }
        else {

            if (currentNode->right == nullptr) {
                currentNode->right = newNode;
            }
            else {
                addNode(currentNode->right, newNode);
            }
        }
    }

    void deleteTree(TreeNode* currentNode) {
        if (currentNode != nullptr) {
            deleteTree(currentNode->left);
            deleteTree(currentNode->right);
            delete currentNode;
        }
    }

    void inOrder(TreeNode* currentNode) {
        if (currentNode != nullptr) {
            inOrder(currentNode->left);

            cout << currentNode->course.courseNumber
                 << ", "
                 << currentNode->course.courseTitle
                 << endl;

            inOrder(currentNode->right);
        }
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    ~BinarySearchTree() {
        deleteTree(root);
    }

    void Clear() {
        deleteTree(root);
        root = nullptr;
    }

    void Insert(Course course) {
        TreeNode* newNode = new TreeNode(course);

        if (root == nullptr) {
            root = newNode;
        }
        else {
            addNode(root, newNode);
        }
    }

    Course Search(string courseNumber) {
        TreeNode* currentNode = root;

        while (currentNode != nullptr) {

            if (courseNumber == currentNode->course.courseNumber) {
                return currentNode->course;
            }
            else if (courseNumber < currentNode->course.courseNumber) {
                currentNode = currentNode->left;
            }
            else {
                currentNode = currentNode->right;
            }
        }

        return Course();
    }

    void PrintCourseList() {
        inOrder(root);
    }
};

// Remove spaces from the beginning and end of a string
string trim(string text) {
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

// Load course data from the file into the Binary Search Tree
bool loadCourses(string fileName, BinarySearchTree& courseTree) {

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Could not open file." << endl;
        return false;
    }

    vector<vector<string>> fileLines;
    vector<string> validCourseNumbers;
    string line;

    while (getline(file, line)) {

        if (line.empty()) {
            cout << "Error: Invalid course data." << endl;
            file.close();
            return false;
        }

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        if (tokens.size() < 2 ||
            tokens[0].empty() ||
            tokens[1].empty()) {

            cout << "Error: Invalid course data." << endl;
            file.close();
            return false;
        }

        if (find(validCourseNumbers.begin(),
                 validCourseNumbers.end(),
                 tokens[0]) != validCourseNumbers.end()) {

            cout << "Error: Duplicate course number." << endl;
            file.close();
            return false;
        }

        validCourseNumbers.push_back(tokens[0]);
        fileLines.push_back(tokens);
    }

    file.close();

    if (fileLines.empty()) {
        cout << "Error: File contains no course data." << endl;
        return false;
    }

    // Validate prerequisites
    for (const auto& tokens : fileLines) {

        for (size_t i = 2; i < tokens.size(); i++) {

            if (!tokens[i].empty() &&
                find(validCourseNumbers.begin(),
                     validCourseNumbers.end(),
                     tokens[i]) == validCourseNumbers.end()) {

                cout << "Error: Invalid prerequisite "
                     << tokens[i] << endl;

                return false;
            }
        }
    }

    // Replace any previously loaded data only after validation succeeds
    courseTree.Clear();

    // Create the Course objects and insert them into the BST
    for (const auto& tokens : fileLines) {

        Course course;

        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); i++) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(tokens[i]);
            }
        }

        courseTree.Insert(course);
    }

    return true;
}

// Convert a string to uppercase
string toUpperCase(string text) {
    transform(text.begin(), text.end(), text.begin(), ::toupper);
    return text;
}

// Print information for one course
void printCourseInformation(BinarySearchTree& courseTree) {

    string courseNumber;

    cout << "What course do you want to know about? ";
    cin >> courseNumber;

    courseNumber = toUpperCase(courseNumber);

    Course course = courseTree.Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course.courseNumber
         << ", "
         << course.courseTitle
         << endl;

    cout << "Prerequisites: ";

    if (course.prerequisites.empty()) {
        cout << "None" << endl;
    }
    else {

        for (size_t i = 0; i < course.prerequisites.size(); i++) {

            Course prerequisiteCourse =
                courseTree.Search(course.prerequisites[i]);

            cout << prerequisiteCourse.courseNumber
                 << ", "
                 << prerequisiteCourse.courseTitle;

            if (i < course.prerequisites.size() - 1) {
                cout << " | ";
            }
        }

        cout << endl;
    }
}

int main() {

    BinarySearchTree courseTree;
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        cout << endl;
        cout << "1. Load Data Structure" << endl;
        cout << "2. Print Course List" << endl;
        cout << "3. Print Course" << endl;
        cout << "9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid menu option." << endl;
            continue;
        }

        if (choice == 1) {

            string fileName;

            cout << "Enter the course data file name: ";
            getline(cin >> ws, fileName);

            if (loadCourses(fileName, courseTree)) {
                dataLoaded = true;
                cout << "Course data loaded." << endl;
            }
            else {
                cout << "Error loading file." << endl;
            }
        }

        else if (choice == 2) {

            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {
                cout << endl;
                cout << "Here is a sample schedule:" << endl;
                cout << endl;

                courseTree.PrintCourseList();
            }
        }

        else if (choice == 3) {

            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {
                printCourseInformation(courseTree);
            }
        }

        else if (choice == 9) {
            cout << "Thank you for using the course planner." << endl;
        }

        else {
            cout << "Invalid menu option." << endl;
        }
    }

    return 0;
}