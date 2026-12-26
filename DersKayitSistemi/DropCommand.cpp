// DropCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "DropCommand.h"
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "InputHelper.h"
#include <iostream>
using namespace std;

DropCommand::DropCommand(Department* dept, Student* student) {
    this->dept = dept;
    this->student = student;
}

string DropCommand::getLabel() const {
    return "Dersten cik";
}

void DropCommand::execute() {
    int courseID = InputHelper::readInt("Ders kimligi: ");
    Course* course = dept->findCourse(courseID);
    course->drop(student->getID());
    cout << "Dersten cikildi.Toplam kredi: " << dept->totalCredits(student->getID())
        << " / " << student->getMaxCredits() << endl;
}