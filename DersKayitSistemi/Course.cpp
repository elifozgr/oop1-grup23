// Course.cpp
// Yazar: Ceren Kokten
// Tarih: 17/12/2026
// Aciklama: Course class'inin gerceklemesi. Bir kural bozulacaksa hicbir veri
//           degistirilmeden exception firlatilir; ekrana hata yazmaz (menu yakalar).
#include "Course.h"

#include <cmath>
#include <iomanip>
#include <iostream>

#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "Enrollment.h"
#include "GradingPolicy.h"
#include "RuleException.h"
#include "NotFoundException.h"

namespace {
    // Ondalikli agirlik toplamini 100 ile karsilastirirken kullanilan tolerans.
    const double EPS = 1e-9;

    // Durumu ekranda gostermek icin yaziya cevirir (Turkce karakter kullanilmaz).
    std::string statusText(CourseStatus s) {
        switch (s) {
        case Open:    return "Acik";
        case Grading: return "Not Girisi";
        default:      return "Kesinlesti";
        }
    }
}

Course::Course(int courseID, const std::string& name, int credits, int capacity,
    Instructor* instructor)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
    instructor(instructor), policy(nullptr), status(Open) {
    if (credits <= 0)
        throw RuleException("Ders kredisi 0'dan buyuk olmalidir.");
    if (capacity <= 0)
        throw RuleException("Ders kapasitesi 0'dan buyuk olmalidir.");
    if (instructor == nullptr)
        throw NotFoundException("Dersi veren ogretim elemani bulunamadi.");
}

Course::~Course() {
    // Composition: degerlendirmeler ve kayitlar Course'a aittir, burada silinir.
    // instructor, policy ve ogrenciler baska yerde yonetilir; silinmez.
    for (size_t i = 0; i < assessments.size(); i++)
        delete assessments[i];
    for (size_t i = 0; i < enrollments.size(); i++)
        delete enrollments[i];
}

Enrollment* Course::findEnrollment(int studentID) const {
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i]->getStudent()->getID() == studentID)
            return enrollments[i];
    }
    return nullptr;
}

void Course::addAssessment(Assessment* a) {
    // Once butun denetimler yapilir, sonra ekleme yapilir (hata olursa veri degismez).
    if (status != Open)
        throw RuleException("Degerlendirme yalnizca ders Open iken eklenebilir.");
    if (a == nullptr)
        throw NotFoundException("Eklenecek degerlendirme bulunamadi.");
    if (totalWeight() + a->getWeight() > 100.0 + EPS)
        throw RuleException("Degerlendirmelerin toplam agirligi 100'u asamaz.");
    // Basarili eklemeden sonra degerlendirmenin sahibi Course olur.
    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    if (status != Open)
        throw RuleException("Notlandirma politikasi yalnizca ders Open iken degistirilebilir.");
    if (p == nullptr)
        throw RuleException("Her dersin bir notlandirma politikasi olmalidir.");
    policy = p;
}

void Course::enroll(Student* s) {
    if (status != Open)
        throw RuleException("Kayit yalnizca ders Open iken yapilabilir.");
    if (s == nullptr)
        throw NotFoundException("Ogrenci bulunamadi.");
    if (findEnrollment(s->getID()) != nullptr)      // Kural 1: ayni derse en fazla bir kayit
        throw RuleException("Ogrenci bu derse zaten kayitli.");
    if (static_cast<int>(enrollments.size()) >= capacity)   // Kural 1: kapasite
        throw RuleException("Ders kapasitesi dolu.");
    enrollments.push_back(new Enrollment(s));
}

void Course::drop(int studentID) {
    if (status != Open)
        throw RuleException("Dersten cikma yalnizca ders Open iken yapilabilir.");
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i]->getStudent()->getID() == studentID) {
            delete enrollments[i];
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw NotFoundException("Ogrenci bu derse kayitli degil.");
}

void Course::startGrading() {
    if (status != Open)
        throw RuleException("Not girisi yalnizca Open durumundaki ders icin baslatilabilir.");
    // Politika Open disinda degistirilemedigi icin eksikse Grading'e gecilmemelidir.
    if (policy == nullptr)
        throw RuleException("Not girisinden once notlandirma politikasi belirlenmelidir.");
    if (std::fabs(totalWeight() - 100.0) > EPS)     // Kural 3: toplam tam 100
        throw RuleException("Not girisi icin degerlendirmelerin toplam agirligi tam 100 olmalidir.");
    status = Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    if (status != Grading)
        throw RuleException("Not yalnizca ders Grading iken girilebilir.");
    Enrollment* e = findEnrollment(studentID);
    if (e == nullptr)
        throw NotFoundException("Ogrenci bu derse kayitli degil.");
    if (index < 0 || index >= static_cast<int>(assessments.size()))
        throw NotFoundException("Degerlendirme bulunamadi.");
    // Not gecersizse validateScore InvalidScoreException firlatir; kayit yapilmaz.
    assessments[index]->validateScore(score);
    e->setScore(index, score);
}

void Course::finalizeGrades() {
    if (status != Grading)
        throw RuleException("Notlar yalnizca ders Grading iken kesinlestirilebilir.");
    for (size_t i = 0; i < enrollments.size(); i++) {
        Enrollment* e = enrollments[i];
        double rawAverage = e->calculateAverage(assessments);
        // Harf notu, iki ondaliga yuvarlanmis ortalamaya gore verilir.
        double avg = std::round(rawAverage * 100.0) / 100.0;
        // Herhangi bir degerlendirmenin isPassing() denetimi basarisizsa passed false olur.
        bool passed = true;
        for (size_t j = 0; j < assessments.size(); j++) {
            if (!assessments[j]->isPassing(e->getScore(static_cast<int>(j))))
                passed = false;
        }
        // Strategy: hangi notlandirmanin kullanildigini Course bilmez, politikaya sorar.
        e->setLetterGrade(policy->letterFor(avg, passed));
    }
    status = Finalized;
}

void Course::printProperties() const {
    std::cout << "Ders No    : " << courseID << "\n"
        << "Ders Adi   : " << name << "\n"
        << "Kredi      : " << credits << "\n"
        << "Kapasite   : " << enrollments.size() << "/" << capacity << "\n"
        << "Durum      : " << statusText(status) << "\n"
        << "Ogretim El.: " << instructor->getTitle() << " " << instructor->getName() << "\n";
}

void Course::printGradeList() const {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << courseID << " " << name << " (" << statusText(status) << ")\n";
    std::cout << std::left << std::setw(8) << "No" << std::setw(24) << "Ad Soyad";
    for (size_t j = 0; j < assessments.size(); j++)
        std::cout << std::setw(12) << assessments[j]->getName();
    std::cout << std::setw(10) << "Ortalama" << "Harf\n";

    for (size_t i = 0; i < enrollments.size(); i++) {
        Enrollment* e = enrollments[i];
        std::cout << std::setw(8) << e->getStudent()->getID()
            << std::setw(24) << e->getStudent()->getName();
        for (size_t j = 0; j < assessments.size(); j++)
            std::cout << std::setw(12) << e->getScore(static_cast<int>(j));
        if (status == Finalized)
            std::cout << std::setw(10) << e->getAverage() << e->getLetterGrade() << "\n";
        else
            std::cout << std::setw(10) << "-" << "-\n";   // henuz hesaplanmadi
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

int Course::getID() const {
    return courseID;
}

int Course::getInstructorID() const {
    return instructor->getID();
}

bool Course::isEnrolled(int studentID) const {
    return findEnrollment(studentID) != nullptr;
}

double Course::totalWeight() const {
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); i++)
        total += assessments[i]->getWeight();
    return total;
}

void Course::printAssessments() const {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << courseID << " " << name << " - Degerlendirmeler\n";
    if (assessments.empty())
        std::cout << "Henuz degerlendirme eklenmemis.\n";
    for (size_t i = 0; i < assessments.size(); i++) {
        std::cout << (i + 1) << ". " << std::left << std::setw(14) << assessments[i]->getName()
            << "Agirlik: %" << assessments[i]->getWeight()
            << "  En yuksek not: " << assessments[i]->getMaxScore() << "\n";
    }
    std::cout << "Toplam agirlik: %" << totalWeight() << "\n";

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

void Course::printStudentResult(int studentID) const {
    Enrollment* e = findEnrollment(studentID);
    if (e == nullptr)
        throw NotFoundException("Ogrenci bu derse kayitli degil.");

    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    std::cout << courseID << " " << name << " (" << credits << " kredi) - "
        << statusText(status) << "\n";
    if (status == Finalized) {
        for (size_t j = 0; j < assessments.size(); j++)
            std::cout << "  " << assessments[j]->getName() << ": "
            << e->getScore(static_cast<int>(j)) << "\n";
        std::cout << "  Ortalama: " << e->getAverage()
            << "  Harf: " << e->getLetterGrade() << "\n";
    }
    else {
        std::cout << "  Notlar henuz kesinlesmedi.\n";
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
CourseStatus Course::getStatus() const { return status; }