// AddAssessmentCommand.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "AddAssessmentCommand.h"
#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "AppException.h"
#include "NotFoundException.h"
#include <iostream>
#include <string>
using namespace std;

AddAssessmentCommand::AddAssessmentCommand(Department& dept, Instructor& instructor)
    : dept(&dept), instructor(&instructor) {
}

AddAssessmentCommand::~AddAssessmentCommand() {
}

string AddAssessmentCommand::getLabel() const {
    return "Degerlendirme ekle";
}

void AddAssessmentCommand::execute() {
    try {
        // Ogretim elemaninin kendi derslerini goster, dersi sec
        dept->printCoursesOfInstructor(instructor->getID());
        int courseID = InputHelper::readInt("Ders kimligi: ");

        // Ders bu ogretim elemanina ait degilse veya yoksa exception firlatir
        Course* course = dept->findOwnCourse(courseID, instructor->getID());
        // findOwnCourse hata firlatmak yerine nullptr donerse de ayni sekilde bildirilir
        if (course == 0) {
            throw NotFoundException("Bu numarali ders sizin derslerinizden biri degil: " + to_string(courseID));
        }

        cout << "Degerlendirme turu:" << endl;
        cout << "1. Sinav (Exam)" << endl;
        cout << "2. Odev (Homework)" << endl;
        cout << "3. Proje (Project)" << endl;
        int type = InputHelper::readInt("Seciminiz: ");

        string name = InputHelper::readLine("Degerlendirme adi: ");
        double weight = InputHelper::readDouble("Agirlik (yuzde): ");

        // Ture gore uygun nesne olusturulur (polymorphism: hepsi Assessment* olarak tutulur)
        Assessment* assessment = 0;
        if (type == 1) {
            double minScore = InputHelper::readDouble("Gecmek icin en dusuk not (yoksa 0): ");
            assessment = new Exam(name, weight, minScore);
        } else if (type == 2) {
            double maxScore = InputHelper::readDouble("Odevin en yuksek notu: ");
            assessment = new Homework(name, weight, maxScore);
        } else if (type == 3) {
            double bonusLimit = InputHelper::readDouble("Ek puan siniri (yoksa 0): ");
            assessment = new Project(name, weight, bonusLimit);
        } else {
            cout << "Hata: Gecersiz degerlendirme turu." << endl;
            return;
        }

        // Kural ihlali (agirlik toplami > 100, ders Open degil vb.) olursa nesne derse eklenmedigi icin burada silinir, bellek sizintisi olmaz.
        try {
            course->addAssessment(assessment);
        } catch (...) {
            delete assessment;
            throw;
        }

        cout << name << " degerlendirmesi " << course->getID()
                  << " numarali derse eklendi." << endl;
    } catch (const AppException& e) {
        cout << "Hata: " << e.what() << endl;
    }
}
