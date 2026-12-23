// Department.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "RuleException.h"
#include "NotFoundException.h"
#include <iostream>
using namespace std;

Department::Department(const string& name)
    : name(name) {
}

Department::~Department() {
    // Composition geregi bolume ait tum ders ve kullanici nesneleri temizlenir
    for (size_t i = 0; i < courses.size(); ++i) {
        delete courses[i];
    }
    courses.clear();

    for (size_t i = 0; i < users.size(); ++i) {
        delete users[i];
    }
    users.clear();
}

string Department::getName() const {
    return name;
}

void Department::addUser(User* user) {
    if (user != nullptr) {
        users.push_back(user);
    }
}

void Department::addCourse(Course* course) {
    if (course != nullptr) {
        courses.push_back(course);
    }
}

User* Department::findUser(int userID) {
    User* found = findById(users, userID);
    if (found == nullptr) {
        throw NotFoundException("Kullanici bulunamadi.");
    }
    return found;
}

const vector<User*>& Department::getUsers() const {
    return users;
}

const vector<Course*>& Department::getCourses() const {
    return courses;
}

User* Department::login(const string& user, const string& pass) {
    // Tum kullanicilar arasinda kullanici adi ve sifre eslesmesi ara
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i] != nullptr && users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw NotFoundException("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) {
    // Template findById fonksiyonu ile dersi ID uzerinden bul
    Course* course = findById(courses, courseID);
    if (course == nullptr) {
        throw NotFoundException("Ders bulunamadi.");
    }
    return course;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw RuleException("Gecersiz ogrenci.");
    }

    Course* course = findCourse(courseID);

    // Kredi limiti kontrolu
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + course->getCredits() > s->getMaxCredits()) {
        throw RuleException("Maksimum kredi limiti asildi.");
    }

    course->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr && courses[i]->isEnrolled(studentID)) {
            total += courses[i]->getCredits();
        }
    }
    return total;
}

Course* Department::findOwnCourse(int courseID, int instructorID) {
    // Ders yoksa findCourse NotFoundException firlatir
    Course* course = findCourse(courseID);

    // Ders bu ogretim elemanina ait degilse yetki hatasi firlat
    if (course->getInstructorID() != instructorID) {
        throw RuleException("Bu ders uzerinde islem yapma yetkiniz yok.");
    }
    return course;
}

void Department::printCoursesOfStudent(int studentID) {
    bool foundAny = false;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr && courses[i]->isEnrolled(studentID)) {
            foundAny = true;
            courses[i]->printProperties();
            courses[i]->printStudentResult(studentID);
        }
    }
    if (!foundAny) {
        cout << "Ogrencinin kayitli oldugu ders bulunamadi." << endl;
    }
}

void Department::printCoursesOfInstructor(int instructorID) {
    bool foundAny = false;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr && courses[i]->getInstructorID() == instructorID) {
            foundAny = true;
            courses[i]->printProperties();
            courses[i]->printAssessments();
        }
    }
    if (!foundAny) {
        cout << "Ogretim elemanina ait ders bulunamadi." << endl;
    }
}

void Department::listCourses() {
    if (courses.empty()) {
        cout << "Bolumde kayitli ders bulunamadi." << endl;
        return;
    }

    cout << "=== " << name << " Ders Listesi ===" << endl;
    for (size_t i = 0; i < courses.size(); ++i) {
        if (courses[i] != nullptr) {
            courses[i]->printProperties();
        }
    }
}
