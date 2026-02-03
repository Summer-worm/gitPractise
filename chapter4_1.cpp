#include<iostream>
#include<cstring>
using namespace std;

struct Student_info{
    string firstname;
    string lastname;
    int age;
    char grade;
};

int main(){
    Student_info student;

    cout << "What is your first name? ";
    getline(cin, student.firstname);
    cout << "What is your last name? ";
    getline(cin, student.lastname);

    cout << "What letter grade do you deserve? ";
    cin >> student.grade;

    cout << "What is your age? ";
    cin >> student.age;

    cout << "\nStudent Information:\n";
    cout << "Name: " << student.firstname << ", " << student.lastname << endl;
    cout << "Age: " << student.age << endl;
    cout << "Grade: " << char(int(student.grade)+1) << endl;

    return 0;
}