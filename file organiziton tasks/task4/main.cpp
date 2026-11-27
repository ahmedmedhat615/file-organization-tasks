#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct Student {
    char name[20];
    int id;
    float grade;
    char delim;
};

int main() {
    ofstream outFile("students.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "Error opening students.txt!" << endl;
        return 1;
    }

    char choice = 'y';

    while (choice == 'y' || choice == 'Y') {
        Student s;
        s.delim = '$';

        cin.ignore(); // لتنظيف الـ newline المتبقي في الـ buffer
        cout << "Enter student name (max 19 chars): ";
        cin.getline(s.name, 20);

        cout << "Enter student ID: ";
        cin >> s.id;

        cout << "Enter student grade: ";
        cin >> s.grade;

        // كتابة السجل بالتنسيق المطلوب: Name, ID, Grade, delim
        outFile << s.name << ", " << s.id << ", " << s.grade << ", " << s.delim << endl;

        cout << "Do you want to add another record? (y/n): ";
        cin >> choice;

        while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N') {
            cout << "Invalid input! Enter 'y' to continue or 'n' to stop: ";
            cin >> choice;
        }
    }

    outFile.close();
    cout << "Student records saved to students.txt successfully." << endl;

    return 0;
}