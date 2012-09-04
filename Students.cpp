/*
 * Student list C++ example.
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

//A struct that holds all information about a student
struct Student {
    string name;
    int year;
    Student(string n, int y) : name(n), year(y) {}
    void print() { cout << "Name: " << name << ", Year: " << year << endl; }
};

int main()
{
    // Variables used to read in and store data
    vector<Student> allStudents;
    string currentName;
    int currentYear;
    char input = 'y';

    while(input != 'n')
    {
        // Ask for and record information about a student
        cout << "Please enter information about a student." << endl;
        cout << "Name: ";
        getline(cin, currentName);
        cout << "Year: ";
        cin >> currentYear;

        // Add the new student to the vector of all students
        allStudents.push_back(Student(currentName, currentYear));

        cout << "\nWould you like to add another student? (y/n) ";
        cin >> input;
        cout << endl;
        cin.ignore();

        // If the user is done entering students
        if(input == 'n')
        {
            // Tell the user which students have been entered
            cout << "\nThe following students were entered: " << endl;
            for ( vector<Student>::iterator i = allStudents.begin();
                  i < allStudents.end(); i++)
            {
                cout << "  ";
                i->print();
            }

            cout << "Goodbye!" << endl;
        }
    }

}
