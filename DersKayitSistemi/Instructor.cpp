// Instructor.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include <iostream>
#include "Instructor.h"
#include "Menu.h"
#include "ShowMyCoursesCommand.h"
#include "AddAssessmentCommand.h"
#include "ChangePolicyCommand.h"
#include "StartGradingCommand.h"
#include "EnterScoreCommand.h"
#include "ShowGradeListCommand.h"
#include "FinalizeGradesCommand.h"
using namespace std;

Instructor::Instructor(int id, const string& name, const string& username, const string& password, const string& academicTitle)
    : User(id, name, username, password), title(academicTitle) {
}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Ogretim Elemani";
}

void Instructor::showMenu(Department& dept) {
    Menu menu("Ogretim Elemani Menusu - " + getName());
    menu.addCommand(new ShowMyCoursesCommand(&dept, this));
    menu.addCommand(new AddAssessmentCommand(dept, *this));
    menu.addCommand(new ChangePolicyCommand(dept, this));
    menu.addCommand(new StartGradingCommand(&dept, this));
    menu.addCommand(new EnterScoreCommand(&dept, this));
    menu.addCommand(new ShowGradeListCommand(&dept, this));
    menu.addCommand(new FinalizeGradesCommand(dept, this));
    menu.run();
}

void Instructor::printProperties() const {
    cout << getID() << " " << title << " " << getName() << " (" << getRole() << ")" << endl;
}