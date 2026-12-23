// CourseTest.cpp
// Yazar: Ceren Kokten
// Tarih: 17/12/2026
// Aciklama: Course kurallarini (Kural 1, 3, 4) ve not hesabini sinar.
#include "CourseTest.h"

#include <iostream>
#include <string>

#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "RuleException.h"
#include "InvalidScoreException.h"
#include "NotFoundException.h"

using namespace std;

namespace {
    int okCount = 0;
    int failCount = 0;

    void check(const string& label, bool condition) {
        if (condition) { okCount++; cout << "[OK]    " << label << "\n"; }
        else { failCount++; cout << "[HATA]  " << label << "\n"; }
    }
}

void CourseTest::run() {
    okCount = 0;
    failCount = 0;
    cout << "=== Course Testleri ===\n";

    Instructor* hoca = new Instructor(1, "Ahmet Yilmaz", "ayilmaz", "1234", "Dr.");
    Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    Student* s3 = new Student(1003, "Can Ozturk", "cozturk", "12345", 30);
    LetterGrading* harf = new LetterGrading();
    Course* c = new Course(101, "Nesne Tabanli Programlama I", 4, 2, hoca);

    check("getID dersin kimligini dondurdu", c->getID() == 101);
    c->printProperties();


    c->enroll(s1);
    c->enroll(s2);
    check("Iki ogrenci basariyla kaydoldu", c->isEnrolled(1001) && c->isEnrolled(1002));

    try {
        c->enroll(s1);
        check("Ayni derse ikinci kayit reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Ayni derse ikinci kayit reddedildi", true);
    }
    catch (...) {
        check("Ayni derse ikinci kayit reddedildi (yanlis exception turu)", false);
    }

    try {
        c->enroll(s3);
        check("Kapasite asimi reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Kapasite asimi reddedildi", true);
    }
    catch (...) {
        check("Kapasite asimi reddedildi (yanlis exception turu)", false);
    }

    check("Reddedilen kayit veriyi degistirmedi",
        !c->isEnrolled(1003) && c->isEnrolled(1001) && c->isEnrolled(1002));

    try {
        c->drop(9999);
        check("Kayitli olmayan ogrenci dersten cikarilamaz (exception firlatilmadi)", false);
    }
    catch (const NotFoundException&) {
        check("Kayitli olmayan ogrenci dersten cikarilamaz", true);
    }
    catch (...) {
        check("Kayitli olmayan ogrenci dersten cikarilamaz (yanlis exception turu)", false);
    }


    c->setPolicy(harf);
    c->addAssessment(new Exam("Vize", 30, 0));
    c->addAssessment(new Homework("Odev", 20, 10));

    try {
        c->startGrading();
        check("Toplam agirlik 100 degilken not girisi baslamadi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Toplam agirlik 100 degilken not girisi baslamadi", true);
    }
    catch (...) {
        check("Toplam agirlik 100 degilken not girisi baslamadi (yanlis exception turu)", false);
    }
    check("Basarisiz startGrading durumu degistirmedi", c->getStatus() == Open);

    Project* fazla = new Project("Proje", 60, 10);
    try {
        c->addAssessment(fazla);
        check("Toplam agirligi 100'u asan degerlendirme reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Toplam agirligi 100'u asan degerlendirme reddedildi", true);
    }
    catch (...) {
        check("Toplam agirligi 100'u asan degerlendirme reddedildi (yanlis exception turu)", false);
    }
    delete fazla;
    check("Reddedilen degerlendirme toplam agirligi degistirmedi",
        c->totalWeight() > 49.99 && c->totalWeight() < 50.01);

    c->addAssessment(new Exam("Final", 50, 40));
    check("Toplam agirlik 100", c->totalWeight() > 99.99 && c->totalWeight() < 100.01);


    try {
        c->enterScore(1001, 0, 70);
        check("Open iken not girilemez (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Open iken not girilemez", true);
    }
    catch (...) {
        check("Open iken not girilemez (yanlis exception turu)", false);
    }

    c->startGrading();
    check("Durum Grading oldu", c->getStatus() == Grading);

    try {
        c->startGrading();
        check("Grading iken tekrar startGrading reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Grading iken tekrar startGrading reddedildi", true);
    }
    catch (...) {
        check("Grading iken tekrar startGrading reddedildi (yanlis exception turu)", false);
    }

    Exam* gecici = new Exam("Gecici", 10, 0);
    try {
        c->addAssessment(gecici);
        check("Grading iken degerlendirme eklenemez (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Grading iken degerlendirme eklenemez", true);
    }
    catch (...) {
        check("Grading iken degerlendirme eklenemez (yanlis exception turu)", false);
    }
    delete gecici;

    try {
        c->setPolicy(harf);
        check("Grading iken politika degistirilemez (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Grading iken politika degistirilemez", true);
    }
    catch (...) {
        check("Grading iken politika degistirilemez (yanlis exception turu)", false);
    }

    try {
        c->drop(1001);
        check("Grading iken dersten cikilamaz (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Grading iken dersten cikilamaz", true);
    }
    catch (...) {
        check("Grading iken dersten cikilamaz (yanlis exception turu)", false);
    }
    check("Reddedilen drop kaydi silmedi", c->isEnrolled(1001));


    try {
        c->enterScore(1001, 0, 150);
        check("Sinav notu 100'den buyuk olamaz (exception firlatilmadi)", false);
    }
    catch (const InvalidScoreException&) {
        check("Sinav notu 100'den buyuk olamaz", true);
    }
    catch (...) {
        check("Sinav notu 100'den buyuk olamaz (yanlis exception turu)", false);
    }

    try {
        c->enterScore(1001, 1, 11);
        check("Odev notu maxScore'u asamaz (exception firlatilmadi)", false);
    }
    catch (const InvalidScoreException&) {
        check("Odev notu maxScore'u asamaz", true);
    }
    catch (...) {
        check("Odev notu maxScore'u asamaz (yanlis exception turu)", false);
    }

    try {
        c->enterScore(9999, 0, 50);
        check("Kayitli olmayan ogrenciye not girilemez (exception firlatilmadi)", false);
    }
    catch (const NotFoundException&) {
        check("Kayitli olmayan ogrenciye not girilemez", true);
    }
    catch (...) {
        check("Kayitli olmayan ogrenciye not girilemez (yanlis exception turu)", false);
    }

    try {
        c->enterScore(1001, 5, 50);
        check("Olmayan degerlendirmeye not girilemez (exception firlatilmadi)", false);
    }
    catch (const NotFoundException&) {
        check("Olmayan degerlendirmeye not girilemez", true);
    }
    catch (...) {
        check("Olmayan degerlendirmeye not girilemez (yanlis exception turu)", false);
    }

    c->enterScore(1001, 0, 70);
    c->enterScore(1001, 1, 8);
    c->enterScore(1001, 2, 60);
    c->enterScore(1002, 0, 85);
    c->enterScore(1002, 1, 10);
    c->enterScore(1002, 2, 35);

    c->finalizeGrades();
    check("Durum Finalized oldu", c->getStatus() == Finalized);
    cout << "\nBeklenen: Ali Kaya 67.00 DC, Ayse Demir 63.00 FF\n";
    c->printGradeList();
    cout << "\n";
    c->printStudentResult(1001);
    cout << "\n";
    c->printAssessments();
    cout << "\n";


    try {
        c->finalizeGrades();
        check("Finalized iken tekrar finalizeGrades reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Finalized iken tekrar finalizeGrades reddedildi", true);
    }
    catch (...) {
        check("Finalized iken tekrar finalizeGrades reddedildi (yanlis exception turu)", false);
    }

    try {
        c->enterScore(1001, 0, 90);
        check("Finalized iken not girilemez (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Finalized iken not girilemez", true);
    }
    catch (...) {
        check("Finalized iken not girilemez (yanlis exception turu)", false);
    }

    try {
        c->startGrading();
        check("Finalized iken startGrading reddedildi (exception firlatilmadi)", false);
    }
    catch (const RuleException&) {
        check("Finalized iken startGrading reddedildi", true);
    }
    catch (...) {
        check("Finalized iken startGrading reddedildi (yanlis exception turu)", false);
    }

    try {
        c->printStudentResult(9999);
        check("Kayitli olmayan ogrencinin sonucu istenemez (exception firlatilmadi)", false);
    }
    catch (const NotFoundException&) {
        check("Kayitli olmayan ogrencinin sonucu istenemez", true);
    }
    catch (...) {
        check("Kayitli olmayan ogrencinin sonucu istenemez (yanlis exception turu)", false);
    }

    cout << "\nSonuc: " << okCount << " basarili, " << failCount << " basarisiz\n";

    delete c;

    delete s1; delete s2; delete s3;
    delete hoca;
}