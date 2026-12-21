
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;

class Student {
public:
    int roll;
    string name;
    string course;
    float marks;

    void addStudent() {
        ofstream file("students.txt", ios::app);

        cout << "\nEnter Roll Number: ";
        cin >> roll;

        cout << "Enter Student Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter Marks: ";
        cin >> marks;

        file << roll << endl;
        file << name << endl;
        file << course << endl;
        file << marks << endl;

        file.close();

        cout << "\nStudent Added Successfully!\n";
    }

    void displayStudents() {
        ifstream file("students.txt");

        if (!file) {
            cout << "\nNo student records found!\n";
            return;
        }

        cout << "\n===== STUDENT RECORDS =====\n";

        while (file >> roll) {
            file.ignore();
            getline(file, name);
            getline(file, course);
            file >> marks;

            cout << "\nRoll Number : " << roll;
            cout << "\nName        : " << name;
            cout << "\nCourse      : " << course;
            cout << "\nMarks       : " << marks << "\n";
        }

        file.close();
    }

    void updateStudent() {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        int searchRoll;
        bool found = false;

        cout << "\nEnter Roll Number to Update: ";
        cin >> searchRoll;

        while (file >> roll) {
            file.ignore();
            getline(file, name);
            getline(file, course);
            file >> marks;

            if (roll == searchRoll) {
                found = true;

                cout << "Enter New Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter New Course: ";
                getline(cin, course);

                cout << "Enter New Marks: ";
                cin >> marks;
            }

            temp << roll << endl;
            temp << name << endl;
            temp << course << endl;
            temp << marks << endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found)
            cout << "\nStudent Updated Successfully!\n";
        else
            cout << "\nStudent Not Found!\n";
    }

    void deleteStudent() {
        ifstream file("students.txt");
        ofstream temp("temp.txt");

        int searchRoll;
        bool found = false;

        cout << "\nEnter Roll Number to Delete: ";
        cin >> searchRoll;

        while (file >> roll) {
            file.ignore();
            getline(file, name);
            getline(file, course);
            file >> marks;

            if (roll == searchRoll) {
                found = true;
                continue;
            }

            temp << roll << endl;
            temp << name << endl;
            temp << course << endl;
            temp << marks << endl;
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found)
            cout << "\nStudent Deleted Successfully!\n";
        else
            cout << "\nStudent Not Found!\n";
    }
};

int main() {
    Student s;
    int choice;

    do {
        cout << "\n================================";
        cout << "\n    STUDENT MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Update Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Exit";
        cout << "\n================================";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            s.addStudent();
            break;

        case 2:
            s.displayStudents();
            break;

        case 3:
            s.updateStudent();
            break;

        case 4:
            s.deleteStudent();
            break;

        case 5:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 5);

    return 0;
}
