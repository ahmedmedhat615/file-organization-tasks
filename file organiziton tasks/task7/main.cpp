#include <iostream>
#include <fstream>
#include <cstdio> // لاستخدام remove و rename

using namespace std;

int main() {
    const char* filename = "grades.txt";
    const char* tempFilename = "temp.txt";

    // 1. إنشاء الملف وكتابة 5 درجات صحيحة (integers)
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error: Could not create " << filename << "!" << endl;
        return 1;
    }

    cout << "Enter 5 integer grades:" << endl;
    for (int i = 0; i < 5; i++) {
        int grade;
        cout << "Grade " << (i + 1) << ": ";
        cin >> grade;
        outFile << grade << endl;
    }
    outFile.close();

    // 2. قراءة الدرجات وطباعتها باستخدام حلقة قراءة صحيحة
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "Error: Could not open " << filename << " for reading!" << endl;
        return 1;
    }

    cout << "\nGrades stored in " << filename << ":" << endl;
    int g;
    while (inFile >> g) {
        cout << g << endl;
    }
    inFile.close();

    // 3. سؤال المستخدم عن درجة لحذفها وإنشاء ملف مؤقت بدونها
    int gradeToDelete;
    cout << "\nEnter a grade to delete: ";
    cin >> gradeToDelete;

    ifstream readForDelete(filename);
    ofstream tempFile(tempFilename);

    if (!readForDelete.is_open() || !tempFile.is_open()) {
        cout << "Error: Could not open files for deletion process!" << endl;
        if (readForDelete.is_open()) readForDelete.close();
        if (tempFile.is_open()) tempFile.close();
        return 1;
    }

    bool found = false;
    while (readForDelete >> g) {
        if (g == gradeToDelete && !found) {
            found = true; // تخطي الدرجة المطلوب حذفها
            continue;
        }
        tempFile << g << endl;
    }

    readForDelete.close();
    tempFile.close();

    // 4. استبدال الملف الأصلي بالملف المؤقت وعرض رسالة نجاح أو خطأ
    if (remove(filename) != 0) {
        cout << "Error: Failed to delete original " << filename << "!" << endl;
        remove(tempFilename);
        return 1;
    }

    if (rename(tempFilename, filename) != 0) {
        cout << "Error: Failed to rename temporary file to " << filename << "!" << endl;
        return 1;
    }

    if (found) {
        cout << "Success: Grade " << gradeToDelete << " was deleted and " << filename << " was updated." << endl;
    } else {
        cout << "Warning: Grade " << gradeToDelete << " was not found. File replaced without removing a matching grade." << endl;
    }

    return 0;
}