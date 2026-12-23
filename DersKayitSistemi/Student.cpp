// Student.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include <iostream>
#include "Student.h"
#include "Menu.h"
#include "ListCoursesCommand.h"
#include "EnrollCommand.h"
#include "DropCommand.h"
#include "ShowMyGradesCommand.h"
using namespace std;

// once taban sinif User'in constructor'i cagrilir
Student::Student(int id, const string& name, const string& username, const string& password, int credits)
    : User(id, name, username, password), maxCredits(credits) {
}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Ogrenci";
}

void Student::showMenu(Department& dept) {
    Menu menu("Ogrenci Menusu - " + getName());
    menu.addCommand(new ListCoursesCommand(&dept));
    menu.addCommand(new EnrollCommand(&dept, this));
    menu.addCommand(new DropCommand(&dept, this));
    menu.addCommand(new ShowMyGradesCommand(&dept, this));
    menu.run();
}

void Student::printProperties() const {
    cout << getID() << " " << getName() << " (" << getRole() << ", en fazla " << maxCredits << " kredi)" << endl;
}