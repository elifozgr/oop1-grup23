// Department.h
// Bolumdeki kullanicilari, dersleri, kayit kurallarini ve yetki kontrollerini yoneten sinif.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class User;
class Student;
class Course;

class Department {
public:
    explicit Department(const std::string& name);
    ~Department();

    // Composition sahiplik nedeniyle kopyalama engellenir
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    // Verilen isaretci vektorunde getID() degerine gore arama yapan genel template fonksiyonu
    template <typename T>
    static T* findById(const std::vector<T*>& items, int id) {
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] != nullptr && items[i]->getID() == id) {
                return items[i];
            }
        }
        return nullptr;
    }

    // Bolum yonetim yardimcilari
    std::string getName() const;
    void addUser(User* user);
    void addCourse(Course* course);
    User* findUser(int userID);

    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    // UML metotlari
    User* login(const std::string& user, const std::string& pass);
    Course* findCourse(int courseID);
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Ekip arayuz anlasmasi ek metotlari
    Course* findOwnCourse(int courseID, int instructorID);
    void printCoursesOfStudent(int studentID);
    void printCoursesOfInstructor(int instructorID);
    void listCourses();

private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;
};

#endif
