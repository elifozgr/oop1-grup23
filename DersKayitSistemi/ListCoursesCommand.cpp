// ListCoursesCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "ListCoursesCommand.h"
#include "Department.h"
using namespace std;

ListCoursesCommand::ListCoursesCommand(Department* dept) {
    this->dept = dept;
}

string ListCoursesCommand::getLabel() const {
    return "Dersleri listele";
}

void ListCoursesCommand::execute() {
    dept->listCourses();
}