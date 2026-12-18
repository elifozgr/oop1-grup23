//  EnterScoreCommand.cpp
// Yazar: Ceren Kokten
// Tarih: 18/12/2026
// Aciklama: Ogretim elemaninin sectigi derste bir ogrencinin bir degerlendirmedeki notunu girer. Hatalar menu tarafindan yakalanir.
#include "EnterScoreCommand.h"

#include <iostream>

#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"

using namespace std;

EnterScoreCommand::EnterScoreCommand(Department* department, Instructor* instructor)
    : department(department), instructor(instructor) {
}

string EnterScoreCommand::getLabel() const {
    return "Not gir";
}

void EnterScoreCommand::execute() {
    cout << "Ders kimligi: ";
    int courseID = InputHelper::readInt();
    Course* course = department->findOwnCourse(courseID, instructor->getID());

    // Kullanici hangi degerlendirmeyi sececegini gorsun (numaralar 1'den baslar).
    course->printAssessments();

    cout << "Ogrenci numarasi: ";
    int studentID = InputHelper::readInt();
    cout << "Degerlendirme numarasi: ";
    int number = InputHelper::readInt();
    cout << "Not: ";
    double score = InputHelper::readDouble();

    // Ekranda numara 1'den baslar, Course::enterScore ise index 0'dan baslar.
    course->enterScore(studentID, number - 1, score);
    cout << "Not kaydedildi.\n";
}