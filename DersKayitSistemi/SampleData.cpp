// SampleData.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "SampleData.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "AppException.h"
#include <iostream>

using namespace std;
namespace {

// Bir ogrenciyi derse kaydeder; kural ihlali olursa mesaji yazdirir, program devam eder
void tryEnroll(Department& dept, Student* s, int courseID) {
    try {
        dept.enroll(s, courseID);
    } catch (const AppException& e) {
        cout << "Ornek veri hatasi: " << e.what() << endl;
    }
}

}

void SampleData::load(Department& dept) {
    // ---------- Ogretim elemanlari (2) ----------
    Instructor* inst1 = new Instructor(1, "Serel Akyol", "sakyol", "12345", "Dr.");
    Instructor* inst2 = new Instructor(2, "Dursun Eser", "deser", "12345", "Prof. Dr.");
    dept.addUser(inst1);
    dept.addUser(inst2);

    // ---------- Ogrenciler (5), en fazla 30 kredi ----------
    Student* s1 = new Student(1001, "Berker Ozer", "Bozer", "12345", 30);
    Student* s2 = new Student(1002, "Mehmet Furuncu", "Mfuruncu", "12345", 30);
    Student* s3 = new Student(1003, "Ceren Kokten", "Ckokten", "12345", 30);
    Student* s4 = new Student(1004, "Elif Ozgur", "Eozgur", "12345", 30);
    Student* s5 = new Student(1005, "Yasin Emrah Yagiz", "Yemrah", "12345", 30);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    try {
        // ---------- Ders 101: Exam + Homework, harf notu (agirliklar: 30 + 20 + 50 = 100) ----------
        Course* c101 = new Course(101, "Nesne Tabanli Programlama I", 4, 30, inst1);
        dept.addCourse(c101);
        c101->addAssessment(new Exam("Midterm", 30));
        c101->addAssessment(new Homework("Homework", 20, 10));
        c101->addAssessment(new Exam("Final", 50, 40));
        c101->setPolicy(new LetterGrading());

        // ---------- Ders 102: Exam + Project, harf notu (40 + 30 + 30 = 100), kapasite 3 ----------
        Course* c102 = new Course(102, "Veri Yapilari", 5, 3, inst2);
        dept.addCourse(c102);
        c102->addAssessment(new Exam("Midterm", 40));
        c102->addAssessment(new Project("Project", 30, 10));
        c102->addAssessment(new Exam("Final", 30, 35));
        c102->setPolicy(new LetterGrading());

        // ---------- Ders 103: Exam + Homework, gecti/kaldi (35 + 15 + 50 = 100) ----------
        Course* c103 = new Course(103, "Diferansiyel Denklemler", 3, 30, inst2);
        dept.addCourse(c103);
        c103->addAssessment(new Exam("Midterm", 35));
        c103->addAssessment(new Homework("Homework", 15, 10));
        c103->addAssessment(new Exam("Final", 50, 40));
        c103->setPolicy(new PassFailGrading());

        // ---------- Ders 104: dort degerlendirme, harf notu (25 + 25 + 10 + 40 = 100) ----------
        Course* c104 = new Course(104, "Sayisal Yontemler", 4, 30, inst1);
        dept.addCourse(c104);
        c104->addAssessment(new Exam("Midterm", 25));
        c104->addAssessment(new Project("Project", 25, 10));
        c104->addAssessment(new Homework("Homework", 10, 10));
        c104->addAssessment(new Exam("Final", 40, 30));
        c104->setPolicy(new LetterGrading());
    } catch (const AppException& e) {
        cout << "Ornek veri hatasi: " << e.what() << endl;
    }

    // ---------- Kayitlar (Department::enroll kredi sinirini de denetler) ----------
    tryEnroll(dept, s1, 101);
    tryEnroll(dept, s2, 101);
    tryEnroll(dept, s3, 101);
    tryEnroll(dept, s4, 101);
    tryEnroll(dept, s5, 101);

    tryEnroll(dept, s1, 102);
    tryEnroll(dept, s2, 102);
    tryEnroll(dept, s3, 102);   // 102 kapasitesi 3: sonraki kayit denemeleri reddedilir

    tryEnroll(dept, s1, 103);
    tryEnroll(dept, s4, 103);
    tryEnroll(dept, s5, 103);

    tryEnroll(dept, s2, 104);
    tryEnroll(dept, s5, 104);
}
