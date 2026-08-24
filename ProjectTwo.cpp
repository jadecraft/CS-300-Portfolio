#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure used to store information for each course
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Node used by the binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course course) {
        this->course = course;
        left = nullptr;
        right = nullptr;
    }
};

// Binary search tree used to store courses
class BinarySearchTree {
private:
    Node* root;

    // Inserts a course into the correct location in the tree
    Node* insertNode(Node* node, Course course) {
        if (node == nullptr) {
            return new Node(course);
        }

        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertNode(node->left, course);
        }
        else {
            node->right = insertNode(node->right, course);
        }

        return node;
    }

    // Searches the tree for a specific course
    Course* searchNode(Node* node, const string& courseNumber) {
        if (node == nullptr) {
            return nullptr;
        }

        if (courseNumber == node->course.courseNumber) {
            return &(node->course);
        }

        if (courseNumber < node->course.courseNumber) {
            return searchNode(node->left, courseNumber);
        }

        return searchNode(node->right, courseNumber);
    }

    // In-order traversal prints courses in alphanumeric order
    void inOrder(Node* node) {
        if (node == nullptr) {
            return;
        }

        inOrder(node->left);

        cout << node->course.courseNumber
             << ", "
             << node->course.courseTitle << endl;

        inOrder(node->right);
    }

    // Deletes nodes when the tree is destroyed
    void deleteTree(Node* node) {
        if (node == nullptr) {
            return;
        }

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    ~BinarySearchTree() {
        deleteTree(root);
    }

    // Adds a course to the tree
    void insert(Course course) {
        root = insertNode(root, course);
    }

    // Searches for and returns a course
    Course* search(const string& courseNumber) {
        return searchNode(root, courseNumber);
    }

    // Prints all courses in sorted order
    void printAllCourses() {
        inOrder(root);
    }
};

// Removes spaces from the beginning and end of a string
string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");

    return text.substr(first, last - first + 1);
}

// Converts a course number to uppercase
string toUpperCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) {
            return static_cast<char>(toupper(c));
        });

    return text;
}

// Splits one line of the CSV file into separate values
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

// Checks whether a course number exists in the course list
bool courseNumberExists(
    const vector<string>& courseNumbers,
    const string& courseNumber) {

    for (const string& number : courseNumbers) {
        if (number == courseNumber) {
            return true;
        }
    }

    return false;
}

// Loads and validates course information from the CSV file
bool loadCourses(
    const string& fileName,
    BinarySearchTree& courseTree) {

    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        cout << "Error: Unable to open the course data file." << endl;
        return false;
    }

    vector<string> courseLines;
    vector<string> allCourseNumbers;
    string line;

    // First pass reads the lines and collects all course numbers
    while (getline(inputFile, line)) {
        line = trim(line);

        if (line.empty()) {
            cout << "Error: An empty line was found in the file." << endl;
            inputFile.close();
            return false;
        }

        vector<string> tokens = splitLine(line);

        if (tokens.size() < 2) {
            cout << "Error: Each line must include a course number "
                 << "and course title." << endl;
            inputFile.close();
            return false;
        }

        if (tokens[0].empty() || tokens[1].empty()) {
            cout << "Error: Course number and course title "
                 << "cannot be empty." << endl;
            inputFile.close();
            return false;
        }

        string courseNumber = toUpperCase(tokens[0]);

        // Prevent duplicate course numbers
        if (courseNumberExists(allCourseNumbers, courseNumber)) {
            cout << "Error: Duplicate course number "
                 << courseNumber << " was found." << endl;
            inputFile.close();
            return false;
        }

        courseLines.push_back(line);
        allCourseNumbers.push_back(courseNumber);
    }

    inputFile.close();

    if (courseLines.empty()) {
        cout << "Error: The course data file is empty." << endl;
        return false;
    }

    // Second pass creates the Course objects
    for (const string& savedLine : courseLines) {
        vector<string> tokens = splitLine(savedLine);

        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.courseTitle = tokens[1];

        // Any values after the title are prerequisites
        for (size_t i = 2; i < tokens.size(); ++i) {
            string prerequisiteNumber = toUpperCase(tokens[i]);

            if (prerequisiteNumber.empty()) {
                continue;
            }

            // Make sure every prerequisite exists in the file
            if (!courseNumberExists(
                    allCourseNumbers,
                    prerequisiteNumber)) {

                cout << "Error: Prerequisite "
                     << prerequisiteNumber
                     << " is not listed as a course in the file."
                     << endl;

                return false;
            }

            course.prerequisites.push_back(prerequisiteNumber);
        }

        courseTree.insert(course);
    }

    return true;
}

// Displays information about one course
void printCourseInformation(
    BinarySearchTree& courseTree,
    string courseNumber) {

    courseNumber = toUpperCase(trim(courseNumber));

    Course* course = courseTree.search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course->courseNumber
         << ", "
         << course->courseTitle << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        for (const string& prerequisiteNumber :
             course->prerequisites) {

            Course* prerequisiteCourse =
                courseTree.search(prerequisiteNumber);

            if (prerequisiteCourse != nullptr) {
                cout << prerequisiteCourse->courseNumber
                     << ", "
                     << prerequisiteCourse->courseTitle
                     << endl;
            }
            else {
                cout << prerequisiteNumber << endl;
            }
        }
    }
}

// Displays the main menu
void displayMenu() {
    cout << endl;
    cout << "Menu:" << endl;
    cout << "1. Load Courses" << endl;
    cout << "2. Print Course List" << endl;
    cout << "3. Print Course Information" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter choice: ";
}

int main() {
    BinarySearchTree courseTree;

    bool dataLoaded = false;
    int userChoice = 0;

    cout << "Welcome to the ABCU Advising Program." << endl;

    while (userChoice != 9) {
        displayMenu();

        // Validate menu input
        if (!(cin >> userChoice)) {
            cout << "Invalid selection. Please try again." << endl;

            cin.clear();
            cin.ignore(10000, '\n');

            continue;
        }

        if (userChoice == 1) {
            string fileName;

            cout << "Enter the course data file name: ";
            cin >> fileName;

            /*
             * A new tree is normally loaded only once during
             * program use. This project requires course data
             * to be loaded before Options 2 and 3 are used.
             */
            if (dataLoaded) {
                cout << "Course data has already been loaded." << endl;
            }
            else {
                dataLoaded = loadCourses(fileName, courseTree);

                if (dataLoaded) {
                    cout << "Course data loaded successfully." << endl;
                }
                else {
                    cout << "Course data was not loaded." << endl;
                }
            }
        }

        else if (userChoice == 2) {
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                cout << endl;
                cout << "Here is a sample schedule:" << endl;

                courseTree.printAllCourses();
            }
        }

        else if (userChoice == 3) {
            if (!dataLoaded) {
                cout << "Please load course data first." << endl;
            }
            else {
                string requestedCourseNumber;

                cout << "Enter a course number: ";
                cin >> requestedCourseNumber;

                printCourseInformation(
                    courseTree,
                    requestedCourseNumber);
            }
        }

        else if (userChoice == 9) {
            cout << "Thank you for using the course planner!" << endl;
        }

        else {
            cout << "Invalid selection. Please try again." << endl;
        }
    }

    return 0;
}