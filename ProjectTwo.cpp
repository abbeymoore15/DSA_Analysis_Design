//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Abigail Moore
// Version     : 1.0
// Description : Project Two: Binary Search Tree 
//============================================================================


#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

struct Course {
    std::string courseNumber;
    std::string title;
    std::vector<std::string> prerequisites;
};

struct TreeNode {
    Course course;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(const Course& newCourse)
        : course(newCourse), left(nullptr), right(nullptr) {}
};

// Removes spaces, tabs, and whitspace
std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

// Splits a comma separated row
std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t start = 0;

    while (true) {
        const std::size_t comma = line.find(',', start);
        if (comma == std::string::npos) {
            fields.push_back(trim(line.substr(start)));
            break;
        }

        fields.push_back(trim(line.substr(start, comma - start)));
        start = comma + 1;
    }

    return fields;
}

// Allows users to lookup with capitol or lowercase letters.
std::string uppercase(std::string value) {
    for (char& character : value) {
        character = static_cast<char>(
            std::toupper(static_cast<unsigned char>(character)));
    }
    return value;
}

// Adds a course to the binary search tree. Returns false for a duplicate key.
bool insertCourse(TreeNode*& node, const Course& course) {
    if (node == nullptr) {
        node = new TreeNode(course);
        return true;
    }

    if (course.courseNumber == node->course.courseNumber) {
        return false;
    }

    if (course.courseNumber < node->course.courseNumber) {
        return insertCourse(node->left, course);
    }

    return insertCourse(node->right, course);
}

// Finds and returns a course node.
TreeNode* findCourse(TreeNode* node, const std::string& courseNumber) {
    while (node != nullptr) {
        if (courseNumber == node->course.courseNumber) {
            return node;
        }

        if (courseNumber < node->course.courseNumber) {
            node = node->left;
        } else {
            node = node->right;
        }
    }

    return nullptr;
}

// Frees every node in the tree.
void clearTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

// Checks that every prereq number refers to a course in the tree.
bool validatePrerequisites(TreeNode* node, TreeNode* root) {
    if (node == nullptr) {
        return true;
    }

    for (const std::string& prerequisiteNumber : node->course.prerequisites) {
        if (findCourse(root, prerequisiteNumber) == nullptr) {
            std::cout << "Error: " << node->course.courseNumber
                      << " requires missing prerequisite "
                      << prerequisiteNumber << ".\n";
            return false;
        }
    }

    return validatePrerequisites(node->left, root) &&
           validatePrerequisites(node->right, root);
}

// Loads the file into the tree.
bool loadCourses(const std::string& fileName, TreeNode*& root) {
    std::ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        std::cout << "Error: Could not open file '" << fileName << "'.\n";
        return false;
    }

    clearTree(root);
    root = nullptr;

    std::string line;
    int lineNumber = 0;
    int coursesLoaded = 0;

    while (std::getline(inputFile, line)) {
        ++lineNumber;
        std::vector<std::string> fields = splitCsvLine(line);

        if (fields.size() == 1 && fields[0].empty()) {
            continue;
        }

        if (fields.size() < 2) {
            std::cout << "Error on line " << lineNumber
                      << ": each row needs a course number and title.\n";
            inputFile.close();
            clearTree(root);
            root = nullptr;
            return false;
        }

        if (fields[0].empty() || fields[1].empty()) {
            std::cout << "Error on line " << lineNumber
                      << ": course number and title cannot be blank.\n";
            inputFile.close();
            clearTree(root);
            root = nullptr;
            return false;
        }

        Course course;
        course.courseNumber = fields[0];
        course.title = fields[1];

        // Empty fields are ignored.
        for (std::size_t index = 2; index < fields.size(); ++index) {
            if (!fields[index].empty()) {
                course.prerequisites.push_back(fields[index]);
            }
        }

        if (!insertCourse(root, course)) {
            std::cout << "Error on line " << lineNumber
                      << ": duplicate course number "
                      << course.courseNumber << ".\n";
            inputFile.close();
            clearTree(root);
            root = nullptr;
            return false;
        }

        ++coursesLoaded;
    }

    inputFile.close();

    if (coursesLoaded == 0) {
        std::cout << "Error: The file contains no courses.\n";
        return false;
    }

    if (!validatePrerequisites(root, root)) {
        clearTree(root);
        root = nullptr;
        return false;
    }

    std::cout << coursesLoaded << " courses loaded successfully.\n";
    return true;
}

// Prints course numbers in ascending alphanumeric order.
void printCourseList(TreeNode* node) {
    if (node == nullptr) {
        return;
    }

    printCourseList(node->left);
    std::cout << node->course.courseNumber << ", "
              << node->course.title << "\n";
    printCourseList(node->right);
}

// Prints one course and its prereq.
void printCourseInformation(TreeNode* root,
                            const std::string& requestedCourseNumber) {
    TreeNode* courseNode = findCourse(root, requestedCourseNumber);
    if (courseNode == nullptr) {
        std::cout << "Course " << requestedCourseNumber << " was not found.\n";
        return;
    }

    const Course& course = courseNode->course;
    std::cout << course.courseNumber << ", " << course.title << "\n";

    if (course.prerequisites.empty()) {
        std::cout << "Prerequisites: None\n";
        return;
    }

    std::cout << "Prerequisites: ";
    for (std::size_t index = 0; index < course.prerequisites.size(); ++index) {
        TreeNode* prerequisiteNode =
            findCourse(root, course.prerequisites[index]);

        if (prerequisiteNode != nullptr) {
            if (index > 0) {
                std::cout << "; ";
            }
            std::cout << prerequisiteNode->course.courseNumber << ", "
                      << prerequisiteNode->course.title;
        }
    }
    std::cout << "\n";
}

void displayMenu() {
    std::cout << "\n1. Load Data Structure.\n"
              << "2. Print Course List.\n"
              << "3. Print Course.\n"
              << "9. Exit\n\n"
              << "What would you like to do? ";
}

int main() {
    TreeNode* courseTree = nullptr;
    bool dataLoaded = false;
    std::string fileName;

    std::cout << "Welcome to the course planner.\n\n"
              << "Enter the course data file name: ";
    std::getline(std::cin, fileName);
    fileName = trim(fileName);

    if (fileName.empty()) {
        std::cout << "Error: A file name is required.\n";
        return 1;
    }

    int option = 0;
    while (option != 9) {
        displayMenu();

        if (!(std::cin >> option)) {
            std::cout << "Invalid input. Please enter a menu number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (option) {
        case 1:
            dataLoaded = loadCourses(fileName, courseTree);
            break;

        case 2:
            if (!dataLoaded) {
                std::cout << "Please load the course data first.\n";
            } else {
                std::cout << "Here is a sample schedule:\n\n";
                printCourseList(courseTree);
            }
            break;

        case 3:
            if (!dataLoaded) {
                std::cout << "Please load the course data first.\n";
            } else {
                std::string courseNumber;
                std::cout << "What course do you want to know about? ";
                std::getline(std::cin, courseNumber);
                printCourseInformation(courseTree, uppercase(trim(courseNumber)));
            }
            break;

        case 9:
            std::cout << "Thank you for using the course planner!\n";
            break;

        default:
            std::cout << option << " is not a valid option.\n";
            break;
        }
    }

    clearTree(courseTree);
    return 0;
}
