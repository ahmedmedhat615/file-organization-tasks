#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Person {
    string name;
    int age;
};

int main() {
    int count;
    cout << "Enter how many persons you want to add: ";
    cin >> count;

    if (count <= 0) {
        cout << "Please enter a valid positive number of persons." << endl;
        return 1;
    }

    // 1. إدخال بيانات الأشخاص وحفظها في ملف persons.txt كـ string و int
    ofstream outFile("persons.txt");
    if (!outFile.is_open()) {
        cout << "Error opening persons.txt for writing!" << endl;
        return 1;
    }

    for (int i = 0; i < count; i++) {
        string name;
        int age;

        cout << "\nPerson " << (i + 1) << ":" << endl;
        cout << "Enter name (single word or without spaces): ";
        cin >> name;
        cout << "Enter age: ";
        cin >> age;

        outFile << name << " " << age << endl;
    }
    outFile.close();

    // 2. قراءة البيانات من الملف وتخزينها في vector من نوع Person
    ifstream inFile("persons.txt");
    if (!inFile.is_open()) {
        cout << "Error opening persons.txt for reading!" << endl;
        return 1;
    }

    vector<Person> persons;
    Person temp;
    while (inFile >> temp.name >> temp.age) {
        persons.push_back(temp);
    }
    inFile.close();

    if (persons.empty()) {
        cout << "No data found in persons.txt!" << endl;
        return 1;
    }

    // إيجاد أصغر عمر وأكبر عمر
    int minAge = persons[0].age;
    int maxAge = persons[0].age;

    for (size_t i = 1; i < persons.size(); i++) {
        if (persons[i].age < minAge) {
            minAge = persons[i].age;
        }
        if (persons[i].age > maxAge) {
            maxAge = persons[i].age;
        }
    }

    // حفظ الأصغر سنًا والأكبر سنًا في ملف results.txt
    ofstream resultFile("results.txt");
    if (!resultFile.is_open()) {
        cout << "Error opening results.txt for writing!" << endl;
        return 1;
    }

    resultFile << "Younger person(s) (Age: " << minAge << "):" << endl;
    for (const auto& p : persons) {
        if (p.age == minAge) {
            resultFile << "- " << p.name << " (" << p.age << ")" << endl;
        }
    }

    resultFile << "\nOlder person(s) (Age: " << maxAge << "):" << endl;
    for (const auto& p : persons) {
        if (p.age == maxAge) {
            resultFile << "- " << p.name << " (" << p.age << ")" << endl;
        }
    }

    resultFile.close();
    cout << "\nResults saved to results.txt successfully!" << endl;

    return 0;
}