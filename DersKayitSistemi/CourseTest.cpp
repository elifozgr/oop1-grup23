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

    // f() cagrisinin Ex turunde bir exception firlatmasini bekler.
    template <typename Ex, typename F>
    void expectThrow(const string& label, F f) {
        try {
            f();
        }
        catch (const Ex&) {
            okCount++; cout << "[OK]    " << label << "\n"; return;
        }
        catch (...) {
            failCount++; cout << "[HATA]  " << label << " (yanlis exception turu)\n"; return;
        }
        failCount++; cout << "[HATA]  " << label << " (exception firlatilmadi)\n";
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

    // --- Kural 1: kayit, tekrar kayit, kapasite ---
    c->enroll(s1);
    c->enroll(s2);
    check("Iki ogrenci basariyla kaydoldu", c->isEnrolled(1001) && c->isEnrolled(1002));
    expectThrow<RuleException>("Ayni derse ikinci kayit reddedildi", [&] { c->enroll(s1); });
    expectThrow<RuleException>("Kapasite asimi reddedildi", [&] { c->enroll(s3); });
    check("Reddedilen kayit veriyi degistirmedi",
        !c->isEnrolled(1003) && c->isEnrolled(1001) && c->isEnrolled(1002));
    expectThrow<NotFoundException>("Kayitli olmayan ogrenci dersten cikarilamaz", [&] { c->drop(9999); });

    // --- Kural 3: agirlik toplami ve not girisi baslangici ---
    c->setPolicy(harf);
    c->addAssessment(new Exam("Vize", 30, 0));
    c->addAssessment(new Homework("Odev", 20, 10));
    expectThrow<RuleException>("Toplam agirlik 100 degilken not girisi baslamadi",
        [&] { c->startGrading(); });
    check("Basarisiz startGrading durumu degistirmedi", c->getStatus() == Open);

    Project* fazla = new Project("Proje", 60, 10);   // 50 + 60 > 100
    expectThrow<RuleException>("Toplam agirligi 100'u asan degerlendirme reddedildi",
        [&] { c->addAssessment(fazla); });
    delete fazla;   // reddedilen degerlendirmenin sahibi cagiran kalir
    check("Reddedilen degerlendirme toplam agirligi degistirmedi",
        c->totalWeight() > 49.99 && c->totalWeight() < 50.01);

    c->addAssessment(new Exam("Final", 50, 40));
    check("Toplam agirlik 100", c->totalWeight() > 99.99 && c->totalWeight() < 100.01);

    // --- Kural 4: durum gecisleri ---
    expectThrow<RuleException>("Open iken not girilemez", [&] { c->enterScore(1001, 0, 70); });
    c->startGrading();
    check("Durum Grading oldu", c->getStatus() == Grading);
    expectThrow<RuleException>("Grading iken tekrar startGrading reddedildi", [&] { c->startGrading(); });

    Exam* gecici = new Exam("Gecici", 10, 0);
    expectThrow<RuleException>("Grading iken degerlendirme eklenemez", [&] { c->addAssessment(gecici); });
    delete gecici;
    expectThrow<RuleException>("Grading iken politika degistirilemez", [&] { c->setPolicy(harf); });
    expectThrow<RuleException>("Grading iken dersten cikilamaz", [&] { c->drop(1001); });
    check("Reddedilen drop kaydi silmedi", c->isEnrolled(1001));

    // --- Not girisi ---
    expectThrow<InvalidScoreException>("Sinav notu 100'den buyuk olamaz", [&] { c->enterScore(1001, 0, 150); });
    expectThrow<InvalidScoreException>("Odev notu maxScore'u asamaz", [&] { c->enterScore(1001, 1, 11); });
    expectThrow<NotFoundException>("Kayitli olmayan ogrenciye not girilemez", [&] { c->enterScore(9999, 0, 50); });
    expectThrow<NotFoundException>("Olmayan degerlendirmeye not girilemez", [&] { c->enterScore(1001, 5, 50); });

    c->enterScore(1001, 0, 70);
    c->enterScore(1001, 1, 8);
    c->enterScore(1001, 2, 60);   // 21 + 16 + 30 = 67.00 -> DC
    c->enterScore(1002, 0, 85);
    c->enterScore(1002, 1, 10);
    c->enterScore(1002, 2, 35);   // 25.5 + 20 + 17.5 = 63.00 ama Final alti -> FF

    c->finalizeGrades();
    check("Durum Finalized oldu", c->getStatus() == Finalized);
    cout << "\nBeklenen: Ali Kaya 67.00 DC, Ayse Demir 63.00 FF\n";
    c->printGradeList();
    cout << "\n";
    c->printStudentResult(1001);
    cout << "\n";
    c->printAssessments();
    cout << "\n";

    // --- Finalized sonrasi hicbir sey degismez ---
    expectThrow<RuleException>("Finalized iken tekrar finalizeGrades reddedildi", [&] { c->finalizeGrades(); });
    expectThrow<RuleException>("Finalized iken not girilemez", [&] { c->enterScore(1001, 0, 90); });
    expectThrow<RuleException>("Finalized iken startGrading reddedildi", [&] { c->startGrading(); });
    expectThrow<NotFoundException>("Kayitli olmayan ogrencinin sonucu istenemez", [&] { c->printStudentResult(9999); });

    cout << "\nSonuc: " << okCount << " basarili, " << failCount << " basarisiz\n";

    delete c;      // degerlendirmeleri ve kayitlari da siler
    delete harf;
    delete s1; delete s2; delete s3;
    delete hoca;
}