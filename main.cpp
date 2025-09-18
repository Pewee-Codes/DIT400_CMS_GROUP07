// main.cpp
// Course Management System (C++11) - single file, arrays only, file persistence
// Compile:
//   Linux/macOS: g++ -std=c++11 -O2 -o cms_cpp main.cpp
//   Windows (MinGW): g++ -std=c++11 -O2 -o cms_cpp.exe main.cpp

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>

using namespace std;

// Configuration
const int MAX_COURSES = 1000;
const string COURSES_FILE = "courses.txt";
const string USERS_FILE = "users.txt";

// Parallel arrays for courses
string courseIds[MAX_COURSES];
string titles[MAX_COURSES];
int creditHours[MAX_COURSES];
int courseCount = 0;

// Utility helpers
string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

bool fileExists(const string &filename) {
    ifstream f(filename.c_str());
    return f.good();
}

// Persistence
void loadCourses() {
    courseCount = 0;
    if (!fileExists(COURSES_FILE)) return;
    ifstream fin(COURSES_FILE.c_str());
    string line;
    while (getline(fin, line) && courseCount < MAX_COURSES) {
        // Expected format: courseId|title|creditHours
        stringstream ss(line);
        string id, title, creditsStr;
        if (!getline(ss, id, '|')) continue;
        if (!getline(ss, title, '|')) continue;
        if (!getline(ss, creditsStr)) continue;
        id = trim(id);
        title = trim(title);
        creditsStr = trim(creditsStr);
        int cr = 0;
        try {
            cr = stoi(creditsStr);
        } catch (...) {
            cr = 0;
        }
        if (id.empty()) continue;
        courseIds[courseCount] = id;
        titles[courseCount] = title;
        creditHours[courseCount] = cr;
        courseCount++;
    }
    fin.close();
}

void saveCourses() {
    ofstream fout(COURSES_FILE.c_str(), ios::trunc);
    for (int i = 0; i < courseCount; ++i) {
        fout << courseIds[i] << "|" << titles[i] << "|" << creditHours[i] << "\n";
    }
    fout.close();
}

// User handling (very simple, plaintext passwords)
bool registerUser(const string &username, const string &password) {
    // Check existing
    if (!fileExists(USERS_FILE)) {
        ofstream out(USERS_FILE.c_str()); out.close();
    }
    ifstream fin(USERS_FILE.c_str());
    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string u, p;
        if (!getline(ss, u, '|')) continue;
        if (!getline(ss, p)) continue;
        u = trim(u);
        if (u == username) {
            fin.close();
            return false; // already exists
        }
    }
    fin.close();
    ofstream fout(USERS_FILE.c_str(), ios::app);
    fout << username << "|" << password << "\n";
    fout.close();
    return true;
}

bool loginUser(const string &username, const string &password) {
    if (!fileExists(USERS_FILE)) return false;
    ifstream fin(USERS_FILE.c_str());
    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string u, p;
        if (!getline(ss, u, '|')) continue;
        if (!getline(ss, p)) continue;
        u = trim(u);
        p = trim(p);
        if (u == username && p == password) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

// Course operations
int findCourseIndexById(const string &id) {
    for (int i = 0; i < courseCount; ++i) {
        if (courseIds[i] == id) return i;
    }
    return -1;
}

bool addCourse(const string &id, const string &title, int credits) {
    if (courseCount >= MAX_COURSES) return false;
    if (id.empty() || title.empty() || credits < 1 || credits > 6) return false;
    // Prevent duplicate courseId
    if (findCourseIndexById(id) != -1) return false;
    courseIds[courseCount] = id;
    titles[courseCount] = title;
    creditHours[courseCount] = credits;
    courseCount++;
    saveCourses();
    return true;
}

bool deleteCourse(const string &id) {
    int idx = findCourseIndexById(id);
    if (idx == -1) return false;
    // Shift left
    for (int i = idx; i < courseCount - 1; ++i) {
        courseIds[i] = courseIds[i+1];
        titles[i] = titles[i+1];
        creditHours[i] = creditHours[i+1];
    }
    courseCount--;
    saveCourses();
    return true;
}

void listAllCourses() {
    if (courseCount == 0) {
        cout << "No courses available.\n";
        return;
    }
    cout << "Listing all courses (" << courseCount << "):\n";
    cout << "---------------------------------------------\n";
    cout << "Course ID\tTitle\t\tCredit Hours\n";
    cout << "---------------------------------------------\n";
    for (int i = 0; i < courseCount; ++i) {
        cout << courseIds[i] << "\t" << titles[i] << "\t" << creditHours[i] << "\n";
    }
    cout << "---------------------------------------------\n";
}

void searchCourseByIdOrTitle(const string &q) {
    string qlow = q;
    // convert to lowercase for simple substring case-insensitive search
    for (size_t i = 0; i < qlow.size(); ++i) qlow[i] = tolower(qlow[i]);
    bool found = false;
    for (int i = 0; i < courseCount; ++i) {
        string idlow = courseIds[i];
        string tlow = titles[i];
        for (size_t j=0;j<idlow.size();++j) idlow[j] = tolower(idlow[j]);
        for (size_t j=0;j<tlow.size();++j) tlow[j] = tolower(tlow[j]);
        if (idlow.find(qlow) != string::npos || tlow.find(qlow) != string::npos) {
            if (!found) {
                cout << "Search results:\n";
                cout << "Course ID\tTitle\t\tCredit Hours\n";
                cout << "---------------------------------------------\n";
            }
            cout << courseIds[i] << "\t" << titles[i] << "\t" << creditHours[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No matching course found for query: " << q << "\n";
    } else {
        cout << "---------------------------------------------\n";
    }
}

bool updateCourse(const string &id, const string &newTitle, int newCredits) {
    int idx = findCourseIndexById(id);
    if (idx == -1) return false;
    if (!newTitle.empty()) titles[idx] = newTitle;
    if (newCredits >= 1 && newCredits <= 6) creditHours[idx] = newCredits;
    saveCourses();
    return true;
}

// Input helpers
string readLineNonEmpty(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        s = trim(s);
        if (!s.empty()) return s;
        cout << "Input cannot be empty. Try again.\n";
    }
}

int readIntInRange(const string &prompt, int minv, int maxv) {
    string s;
    int v;
    while (true) {
        cout << prompt;
        getline(cin, s);
        s = trim(s);
        try {
            v = stoi(s);
            if (v >= minv && v <= maxv) return v;
            cout << "Enter a number between " << minv << " and " << maxv << ".\n";
        } catch (...) {
            cout << "Invalid number. Try again.\n";
        }
    }
}

// Menus
void showMainMenu() {
    cout << "\n=== Course Management System ===\n";
    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "3. Exit\n";
    cout << "Select option: ";
}

void showCourseMenu() {
    cout << "\n--- Courses Menu ---\n";
    cout << "1. Add Course\n";
    cout << "2. Delete Course\n";
    cout << "3. Search Course\n";
    cout << "4. Update Course\n";
    cout << "5. List All Courses\n";
    cout << "6. Logout\n";
    cout << "Select option: ";
}

void runCourseSession(const string &username) {
    cout << "Welcome, " << username << "!\n";
    while (true) {
        showCourseMenu();
        string opt;
        getline(cin, opt);
        opt = trim(opt);
        if (opt == "1") {
            string id = readLineNonEmpty("Enter course ID (no pipes '|'): ");
            if (id.find('|') != string::npos) { cout << "Invalid character '|' in ID.\n"; continue; }
            string title = readLineNonEmpty("Enter course title (no pipes '|'): ");
            if (title.find('|') != string::npos) { cout << "Invalid character '|' in title.\n"; continue; }
            int cr = readIntInRange("Enter credit hours (1-6): ", 1, 6);
            if (addCourse(id, title, cr)) {
                cout << "Course added successfully.\n";
            } else {
                cout << "Failed to add course. Course ID may already exist, invalid data, or storage limit reached.\n";
            }
        } else if (opt == "2") {
            string id = readLineNonEmpty("Enter course ID to delete: ");
            if (deleteCourse(id)) {
                cout << "Course deleted.\n";
            } else {
                cout << "Course not found.\n";
            }
        } else if (opt == "3") {
            string q = readLineNonEmpty("Enter course ID or title substring to search: ");
            searchCourseByIdOrTitle(q);
        } else if (opt == "4") {
            string id = readLineNonEmpty("Enter course ID to update: ");
            int idx = findCourseIndexById(id);
            if (idx == -1) {
                cout << "Course not found.\n";
            } else {
                cout << "Current title: " << titles[idx] << ", credit hours: " << creditHours[idx] << "\n";
                cout << "Enter new title (leave empty to keep unchanged): ";
                string newTitle;
                getline(cin, newTitle);
                newTitle = trim(newTitle);
                cout << "Enter new credit hours (1-6) or leave empty to keep unchanged: ";
                string creditsStr;
                getline(cin, creditsStr);
                creditsStr = trim(creditsStr);
                int newCr = creditHours[idx];
                if (!creditsStr.empty()) {
                    try {
                        int tmp = stoi(creditsStr);
                        if (tmp < 1 || tmp > 6) {
                            cout << "Invalid credit hours. Update cancelled.\n";
                            continue;
                        }
                        newCr = tmp;
                    } catch (...) {
                        cout << "Invalid number. Update cancelled.\n";
                        continue;
                    }
                }
                if (updateCourse(id, newTitle, newCr)) {
                    cout << "Course updated successfully.\n";
                } else {
                    cout << "Update failed.\n";
                }
            }
        } else if (opt == "5") {
            listAllCourses();
        } else if (opt == "6") {
            cout << "Logging out...\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }
}

int main() {
    // Load courses into arrays
    loadCourses();

    cout << "=== Simple Course Management System ===\n";
    while (true) {
        showMainMenu();
        string choice;
        getline(cin, choice);
        choice = trim(choice);
        if (choice == "1") {
            string username = readLineNonEmpty("Choose username: ");
            string password = readLineNonEmpty("Choose password: ");
            if (registerUser(username, password)) {
                cout << "Registration successful. You can now login.\n";
            } else {
                cout << "Registration failed: username already exists.\n";
            }
        } else if (choice == "2") {
            string username = readLineNonEmpty("Username: ");
            string password;
            cout << "Password: ";
            getline(cin, password);
            password = trim(password);
            if (loginUser(username, password)) {
                cout << "Login successful.\n";
                runCourseSession(username);
            } else {
                cout << "Login failed: invalid credentials.\n";
            }
        } else if (choice == "3") {
            cout << "Exiting. Goodbye.\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
