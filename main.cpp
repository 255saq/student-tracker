#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Subject {
    string name;
    float grade;
};

struct Student {
    string name;
    vector<Subject> subjects;
};

float calculateGPA(vector<Subject>& subjects) {
    float total = 0;
    for (auto& s : subjects) {
        total += s.grade;
    }
    return subjects.empty() ? 0 : total / subjects.size();
}

void saveToFile(Student& student) {
    ofstream file("student.txt");
    file << student.name << endl;
    for (auto& s : student.subjects) {
        file << s.name << " " << s.grade << endl;
    }
    file.close();
}

void loadFromFile(Student& student) {
    ifstream file("student.txt");
    if (!file) return;

    file >> student.name;
    Subject s;
    while (file >> s.name >> s.grade) {
        student.subjects.push_back(s);
    }
    file.close();
}

int main() {
    Student student;
    loadFromFile(student);

    int choice;
    do {
        cout << "\n1. Add Subject\n2. Show GPA\n3. Save\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            Subject s;
            cout << "Subject name: ";
            cin >> s.name;
            cout << "Grade: ";
            cin >> s.grade;
            student.subjects.push_back(s);
        }
        else if (choice == 2) {
            cout << "GPA: " << calculateGPA(student.subjects) << endl;
        }
        else if (choice == 3) {
            saveToFile(student);
            cout << "Saved.\n";
        }

    } while (choice != 0);

    return 0;
}