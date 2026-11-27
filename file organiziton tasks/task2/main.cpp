#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    // 1. كتابة الجملة الأولى في الملف welcome.txt
    ofstream outFile("welcome.txt");
    if (!outFile.is_open()) {
        cout << "Error opening welcome.txt for writing!" << endl;
        return 1;
    }

    outFile << "Hello Everybody";
    outFile.close();

    // 2. قراءة محتوى الملف
    ifstream inFile("welcome.txt");
    if (!inFile.is_open()) {
        cout << "Error opening welcome.txt for reading!" << endl;
        return 1;
    }

    string content;
    getline(inFile, content);
    inFile.close();

    // 3. البحث عن "body" واستبدالها بـ "one"
    string target = "body";
    string replacement = "one";
    size_t pos = content.find(target);

    if (pos != string::npos) {
        content.replace(pos, target.length(), replacement);
    }

    // 4. كتابة النتيجة النهائية ("Hello Everyone") في نفس الملف
    ofstream updateFile("welcome.txt");
    if (!updateFile.is_open()) {
        cout << "Error updating welcome.txt!" << endl;
        return 1;
    }

    updateFile << content;
    updateFile.close();

    cout << "Final result written to welcome.txt: " << content << endl;

    return 0;
}