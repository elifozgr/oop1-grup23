// ShowMyGradesCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "ShowMyGradesCommand.h"
#include "Department.h"
#include "Student.h"
#include <iostream>
using namespace std;

ShowMyGradesCommand::ShowMyGradesCommand(Department* dept, Student* student) {
    this->dept = dept;
    this->student = student;
}

string ShowMyGradesCommand::getLabel() const {
    return "Derslerim ve notlarim";
}

void ShowMyGradesCommand::execute() {
    cout << "Toplam kredi: " << dept->totalCredits(student->getID())
        << " / " << student->getMaxCredits() << endl;
    dept->printCoursesOfStudent(student->getID());
}