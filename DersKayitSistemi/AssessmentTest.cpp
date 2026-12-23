// AssessmentTest.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "AssessmentTest.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "AppException.h"
#include "RuleException.h"
#include "InvalidScoreException.h"
#include "NotFoundException.h"
#include <iostream>
#include <cmath>

using namespace std;
namespace {

bool approxEqual(double a, double b, double eps = 1e-6) {
    return fabs(a - b) < eps;
}

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& description) {
    if (condition) {
        ++passed;
        cout << "  [GECTI] " << description << endl;
    } else {
        ++failed;
        cout << "  [KALDI] " << description << endl;
    }
}

// validateScore bir InvalidScoreException firlatiyor mu?
bool scoreRejected(const Assessment& a, double score) {
    try {
        a.validateScore(score);
    } catch (const InvalidScoreException&) {
        return true;
    }
    return false;
}

}

void AssessmentTest::run() {
    passed = 0;
    failed = 0;
    cout << "=== Assessment Testleri ===" << endl;

    // Polymorphism: hepsi Assessment* olarak tutulur
    Assessment* midterm = new Exam("Midterm", 30);
    Assessment* hw = new Homework("Homework", 20, 10);
    Assessment* finalExam = new Exam("Final", 50, 40);
    Assessment* project = new Project("Project", 25, 10);

    cout << "-- contribution --" << endl;
    // PDF ornegi: 70, 8, 60 -> 21 + 16 + 30 = 67
    check(approxEqual(midterm->contribution(70), 21.0), "Exam contribution: 30 * 70 / 100 = 21");
    check(approxEqual(hw->contribution(8), 16.0), "Homework contribution: 20 * 8 / 10 = 16");
    check(approxEqual(finalExam->contribution(60), 30.0), "Exam contribution: 50 * 60 / 100 = 30");
    check(approxEqual(project->contribution(105), 26.25), "Project contribution bonuslu: 25 * 105 / 100 = 26.25");

    cout << "-- getMaxScore --" << endl;
    check(approxEqual(midterm->getMaxScore(), 100.0), "Exam maks. not 100");
    check(approxEqual(hw->getMaxScore(), 10.0), "Homework maks. not 10");
    check(approxEqual(project->getMaxScore(), 110.0), "Project maks. not 100 + bonusLimit = 110");

    cout << "-- validateScore --" << endl;
    check(!scoreRejected(*midterm, 0), "Exam: 0 gecerli");
    check(!scoreRejected(*midterm, 100), "Exam: 100 gecerli");
    check(scoreRejected(*midterm, 100.5), "Exam: 100.5 reddedilir");
    check(scoreRejected(*midterm, -1), "Exam: -1 reddedilir");
    check(!scoreRejected(*hw, 10), "Homework: 10 gecerli");
    check(scoreRejected(*hw, 11), "Homework: 11 reddedilir");
    check(!scoreRejected(*project, 110), "Project: 110 (bonus dahil) gecerli");
    check(scoreRejected(*project, 111), "Project: 111 reddedilir");

    cout << "-- isPassing --" << endl;
    check(finalExam->isPassing(40), "Exam minScore=40: 40 gecer");
    check(!finalExam->isPassing(35), "Exam minScore=40: 35 kalir");
    check(midterm->isPassing(0), "Exam minScore=0: 0 gecer");
    check(hw->isPassing(0), "Homework varsayilan olarak her zaman gecer");
    check(project->isPassing(0), "Project varsayilan olarak her zaman gecer");

    cout << "-- Gecersiz olusturma --" << endl;
    bool thrown = false;
    try { Exam bad("Bad", 0); } catch (const RuleException&) { thrown = true; }
    check(thrown, "weight = 0 icin RuleException");

    thrown = false;
    try { Exam bad("Bad", -5); } catch (const RuleException&) { thrown = true; }
    check(thrown, "weight < 0 icin RuleException");

    thrown = false;
    try { Exam bad("Bad", 10, 120); } catch (const RuleException&) { thrown = true; }
    check(thrown, "minScore > 100 icin RuleException");

    thrown = false;
    try { Homework bad("Bad", 10, 0); } catch (const RuleException&) { thrown = true; }
    check(thrown, "Homework maxScore = 0 icin RuleException");

    thrown = false;
    try { Project bad("Bad", 10, -1); } catch (const RuleException&) { thrown = true; }
    check(thrown, "Project bonusLimit < 0 icin RuleException");

    cout << "-- Exception hiyerarsisi --" << endl;
    thrown = false;
    try {
        midterm->validateScore(500);
    } catch (const AppException& e) {
        thrown = true;
        cout << "  Yakalanan mesaj: " << e.what() << endl;
    }
    check(thrown, "InvalidScoreException, AppException olarak yakalanabilir");

    thrown = false;
    try {
        throw NotFoundException("Ders bulunamadi");
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    check(thrown, "NotFoundException, runtime_error olarak yakalanabilir");

    delete midterm;
    delete hw;
    delete finalExam;
    delete project;

    cout << "Sonuc: " << passed << " gecti, " << failed << " kaldi." << endl;
}
