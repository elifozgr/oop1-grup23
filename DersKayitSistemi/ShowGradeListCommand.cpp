//  ShowGradeListCommand.cpp
// Yazar: Ceren Kokten
// Tarih: 18/12/2026
// Aciklama: Ogretim elemaninin sectigi dersin not listesini gosterir. Hatalar menu tarafindan yakalanir.
#include "ShowGradeListCommand.h"

#include <iostream>

#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"

using namespace std;

ShowGradeListCommand::ShowGradeListCommand(Department* department, Instructor* instructor)
    : department(department), instructor(instructor) {
}

string ShowGradeListCommand::getLabel() const {
    return "Not listesini goster";
}

void ShowGradeListCommand::execute() {
    cout << "Ders kimligi: ";
    int courseID = InputHelper::readInt();
    Course* course = department->findOwnCourse(courseID, instructor->getID());
    course->printGradeList();
}