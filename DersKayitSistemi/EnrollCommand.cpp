// EnrollCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "EnrollCommand.h"
#include "Department.h"
#include "Student.h"
#include "InputHelper.h"
#include <iostream>
using namespace std;

EnrollCommand::EnrollCommand(Department* dept, Student* student) {
    this->dept = dept;
    this->student = student;
}

string EnrollCommand::getLabel() const {
    return "Derse kaydol";
}

// Kapasite,tekrar kayit ve kredi kurallarini Department ve Course denetler,ihlal olursa exception firlatilir ve Menu hatayi yazar
void EnrollCommand::execute() {
    int courseID = InputHelper::readInt("Ders kimligi: ");
    dept->enroll(student, courseID);
    cout << "Kayit basarili.Toplam kredi: " << dept->totalCredits(student->getID())
        << " / " << student->getMaxCredits() << endl;
}