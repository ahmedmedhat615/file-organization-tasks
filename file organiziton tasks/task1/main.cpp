#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string line;

    // 1. فتح الملف للقراءة وعرض محتوياته
    ifstream inFile("fruit.txt");
    if (!inFile.is_open()) {
        cout << "Error opening fruit.txt for reading!" << endl;
        return 1;
    }

    cout << "Contents of fruit.txt:" << endl;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();

    // 2. فتح الملف في وضع الإضافة (append) لكتابة Fresh Fruits دون مسح المحتوى القديم
    ofstream outFile("fruit.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "Error opening fruit.txt for writing!" << endl;
        return 1;
    }

    outFile << "Fresh Fruits" << endl;
    outFile.close();

    cout << "\n\"Fresh Fruits\" has been added to fruit.txt successfully." << endl;

    return 0;
}