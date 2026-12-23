// FinalizeGradesCommand.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "FinalizeGradesCommand.h"
#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"
#include <iostream>
using namespace std;

FinalizeGradesCommand::FinalizeGradesCommand(Department& dept, int instructorID)
    : dept(dept), instructorID(instructorID) {
}

FinalizeGradesCommand::FinalizeGradesCommand(Department& dept, Instructor* instructor)
    : dept(dept), instructorID(instructor != nullptr ? instructor->getID() : -1) {
}

string FinalizeGradesCommand::getLabel() const {
    return "Ders notlarini kesinlestir";
}

void FinalizeGradesCommand::execute() {
    // Kullanicidan ders ID'si alinir ve yetki kontrolu ile ders bulunur
    int courseID = InputHelper::readInt("Notlari kesinlestirilecek ders ID: ");
    Course* course = dept.findOwnCourse(courseID, instructorID);

    // Ders notlari kesinlestirilir
    course->finalizeGrades();
    cout << "Ders notlari basariyla kesinlestirildi." << endl;
}
