//EnterScoreCommand.cpp
// Yazar: Ceren Kokten
// Tarih: 18/12/2026
// Aciklama: Ogretim elemaninin sectigi derste bir ogrencinin bir degerlendirmedeki notunu girer. Hatalar menu tarafindan yakalanir.
#include "EnterScoreCommand.h"

#include <iostream>

#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"

EnterScoreCommand::EnterScoreCommand(Department* department, Instructor* instructor)
    : department(department), instructor(instructor) {
}

std::string EnterScoreCommand::getLabel() const {
    return "Not gir";
}

void EnterScoreCommand::execute() {
    std::cout << "Ders kimligi: ";
    int courseID = InputHelper::readInt();
    Course* course = department->findOwnCourse(courseID, instructor->getID());

    // Kullanici hangi degerlendirmeyi sececegini gorsun (numaralar 1'den baslar).
    course->printAssessments();

    std::cout << "Ogrenci numarasi: ";
    int studentID = InputHelper::readInt();
    std::cout << "Degerlendirme numarasi: ";
    int number = InputHelper::readInt();
    std::cout << "Not: ";
    double score = InputHelper::readDouble();

    // Ekranda numara 1'den baslar, Course::enterScore ise indeks 0'dan baslar.
    course->enterScore(studentID, number - 1, score);
    std::cout << "Not kaydedildi.\n";
}