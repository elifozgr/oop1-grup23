// DepartmentTest.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "DepartmentTest.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Enrollment.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Assessment.h"
#include "RuleException.h"
#include "NotFoundException.h"
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

namespace {

// Enrollment ortalama hesaplama testleri icin yardimci Assessment alt sinifi
class TestAssessment : public Assessment {
public:
    TestAssessment(const string& name, double weight)
        : Assessment(name, weight), testWeight(weight) {
    }

    double contribution(double score) const override {
        return score * testWeight;
    }

    double getMaxScore() const override {
        return 100.0;
    }

private:
    double testWeight;
};

// Tek bir test kosulunu kontrol eder ve sonucu raporlar
void check(bool condition, const string& testName, int& passed, int& failed) {
    if (condition) {
        ++passed;
        cout << "[PASS] " << testName << endl;
    } else {
        ++failed;
        cout << "[FAIL] " << testName << endl;
    }
}

bool approxEqual(double a, double b, double eps = 1e-6) {
    return fabs(a - b) < eps;
}

} // namespace

void DepartmentTest::run() {
    int passed = 0;
    int failed = 0;

    cout << "=== DepartmentTest Basliyor ===" << endl;

    // 1. Notlandirma Politikalari Testleri (LetterGrading & PassFailGrading)
    cout << "\n--- 1. Notlandirma Politikalari Testleri ---" << endl;
    LetterGrading letterPolicy;
    PassFailGrading passFailPolicy;

    check(letterPolicy.letterFor(95.0, false) == "FF", "LetterGrading: passed=false iken 95 -> FF", passed, failed);
    check(letterPolicy.letterFor(90.0, true) == "AA", "LetterGrading: 90.0 -> AA", passed, failed);
    check(letterPolicy.letterFor(89.996, true) == "AA", "LetterGrading: 89.996 yuvarlama -> AA", passed, failed);
    check(letterPolicy.letterFor(89.994, true) == "BA", "LetterGrading: 89.994 yuvarlama -> BA", passed, failed);
    check(letterPolicy.letterFor(85.0, true) == "BA", "LetterGrading: 85.0 -> BA", passed, failed);
    check(letterPolicy.letterFor(80.0, true) == "BB", "LetterGrading: 80.0 -> BB", passed, failed);
    check(letterPolicy.letterFor(75.0, true) == "CB", "LetterGrading: 75.0 -> CB", passed, failed);
    check(letterPolicy.letterFor(70.0, true) == "CC", "LetterGrading: 70.0 -> CC", passed, failed);
    check(letterPolicy.letterFor(65.0, true) == "DC", "LetterGrading: 65.0 -> DC", passed, failed);
    check(letterPolicy.letterFor(60.0, true) == "DD", "LetterGrading: 60.0 -> DD", passed, failed);
    check(letterPolicy.letterFor(50.0, true) == "FD", "LetterGrading: 50.0 -> FD", passed, failed);
    check(letterPolicy.letterFor(49.99, true) == "FF", "LetterGrading: 49.99 -> FF", passed, failed);

    check(passFailPolicy.letterFor(60.0, true) == "YT", "PassFailGrading: 60.0 ve passed=true -> YT", passed, failed);
    check(passFailPolicy.letterFor(59.99, true) == "YZ", "PassFailGrading: 59.99 ve passed=true -> YZ", passed, failed);
    check(passFailPolicy.letterFor(85.0, false) == "YZ", "PassFailGrading: 85.0 ve passed=false -> YZ", passed, failed);

    // 2. Enrollment Ortalama Hesaplama ve Yuvarlama Testleri
    cout << "\n--- 2. Enrollment Ortalama ve Yuvarlama Testleri ---" << endl;
    Student s1(101, "Ali Yilmaz", "ali", "1234", 10);
    Enrollment enrollment(&s1);

    TestAssessment a1("Vize", 1.0 / 3.0);
    TestAssessment a2("Final", 2.0 / 3.0);
    vector<Assessment*> assessments;
    assessments.push_back(&a1);
    assessments.push_back(&a2);

    // Girilmemis ikinci not 0 sayilmali: 90 * (1/3) + 0 = 30.0
    enrollment.setScore(0, 90.0);
    double partialAvg = enrollment.calculateAverage(assessments);
    check(approxEqual(partialAvg, 30.0), "Enrollment: girilmemis not 0 sayilir (30.0)", passed, failed);

    // Yuvarlama kontrolu: 80*(1/3) + 90*(2/3) = 86.6666... -> 86.67
    enrollment.setScore(0, 80.0);
    enrollment.setScore(1, 90.0);
    double roundedAvg = enrollment.calculateAverage(assessments);
    check(approxEqual(roundedAvg, 86.67), "Enrollment: iki ondaliga yuvarlama (86.67)", passed, failed);

    // 100.0 ust sinir kontrolu: 120*(1/3) + 120*(2/3) = 120 -> 100.0
    enrollment.setScore(0, 120.0);
    enrollment.setScore(1, 120.0);
    double cappedAvg = enrollment.calculateAverage(assessments);
    check(approxEqual(cappedAvg, 100.0), "Enrollment: 100.0 ust sinir kontrolu", passed, failed);

    enrollment.setLetterGrade("AA");
    check(enrollment.getLetterGrade() == "AA", "Enrollment: harf notu kaydetme/okuma", passed, failed);

    bool negativeIndexThrown = false;
    try {
        enrollment.setScore(-1, 50.0);
    } catch (const RuleException&) {
        negativeIndexThrown = true;
    }
    check(negativeIndexThrown, "Enrollment: negatif indeks RuleException firlatir", passed, failed);

    // 3. Department Giris, Kredi Limiti ve Yetki Kontrolleri
    cout << "\n--- 3. Department Kredi ve Yetki Kontrol Testleri ---" << endl;
    Department dept("Bilgisayar Muhendisligi");

    // Department composition geregi yikicida users ve courses elemanlarini delete eder
    Instructor* inst1 = new Instructor(201, "Ayse Demir", "ayse", "pass1", "Prof. Dr.");
    Instructor* inst2 = new Instructor(202, "Kemal Kaya", "kemal", "pass2", "Dr. Ogr. Uyesi");
    Student* student = new Student(102, "Zeynep Ak", "zeynep", "pass3", 10);

    dept.addUser(inst1);
    dept.addUser(inst2);
    dept.addUser(student);

    Course* c1 = new Course(1001, "Nesne Yonelimli Programlama", 6, 40, inst1);
    Course* c2 = new Course(1002, "Veri Yapilari", 5, 40, inst2);
    Course* c3 = new Course(1003, "Algoritmalar", 4, 40, inst1);

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);

    // Login ve template findById kontrolleri
    User* loggedIn = dept.login("zeynep", "pass3");
    check(loggedIn == student, "Department: dogru kullanici ile login", passed, failed);

    bool loginFailedThrown = false;
    try {
        dept.login("zeynep", "yanlis");
    } catch (const NotFoundException&) {
        loginFailedThrown = true;
    }
    check(loginFailedThrown, "Department: hatali login NotFoundException firlatir", passed, failed);

    check(dept.findCourse(1001) == c1, "Department: findCourse mevcut dersi bulur", passed, failed);

    bool courseNotFoundThrown = false;
    try {
        dept.findCourse(9999);
    } catch (const NotFoundException&) {
        courseNotFoundThrown = true;
    }
    check(courseNotFoundThrown, "Department: olmayan ders NotFoundException firlatir", passed, failed);

    // Kredi limiti kontrolleri (maxCredits = 10)
    dept.enroll(student, 1001); // 6 kredi -> toplam 6
    check(dept.totalCredits(student->getID()) == 6, "Department: ilk ders kaydi sonrasi toplam kredi 6", passed, failed);

    bool creditLimitThrown = false;
    try {
        dept.enroll(student, 1002); // 6 + 5 = 11 > 10 -> RuleException
    } catch (const RuleException&) {
        creditLimitThrown = true;
    }
    check(creditLimitThrown, "Department: kredi limiti asiminda RuleException firlatir", passed, failed);

    dept.enroll(student, 1003); // 6 + 4 = 10 <= 10 -> basarili
    check(dept.totalCredits(student->getID()) == 10, "Department: sinirda kayit sonrasi toplam kredi 10", passed, failed);

    // Yetki kontrolleri (findOwnCourse)
    Course* ownCourse = dept.findOwnCourse(1001, inst1->getID());
    check(ownCourse == c1, "Department: hoca kendi dersine erisebilir", passed, failed);

    bool unauthorizedThrown = false;
    try {
        dept.findOwnCourse(1001, inst2->getID());
    } catch (const RuleException&) {
        unauthorizedThrown = true;
    }
    check(unauthorizedThrown, "Department: baska hocanin dersine erisimde RuleException firlatir", passed, failed);

    bool ownCourseNotFoundThrown = false;
    try {
        dept.findOwnCourse(9999, inst1->getID());
    } catch (const NotFoundException&) {
        ownCourseNotFoundThrown = true;
    }
    check(ownCourseNotFoundThrown, "Department: findOwnCourse olmayan derste NotFoundException firlatir", passed, failed);

    cout << "\n=== DepartmentTest Tamamlandi ===" << endl;
    cout << "Toplam: " << (passed + failed) << ", Basarili: " << passed << ", Basarisiz: " << failed << endl;
}
