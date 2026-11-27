#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    // الأسماء المعطاة في السؤال
    vector<string> students = {
        "Hadeer Mahmoud",
        "Youssef Ali",
        "Ahmed Mostafa",
        "Esraa Ebrahim"
    };

    // ترتيب الأسماء تصاعديًا (أبجديًا من A إلى Z)
    sort(students.begin(), students.end());

    cout << "Students sorted in ascending order:" << endl;
    for (const string& name : students) {
        cout << name << endl;
    }

    return 0;
}