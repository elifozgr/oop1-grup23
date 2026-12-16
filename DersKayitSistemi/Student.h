// Student.h
// Derslere kaydolan kullanici.
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"

class Student : public User {
public:
    Student(int studentID, const std::string& name, const std::string& username, const std::string& password, int maxCredits = 30);

    int getMaxCredits() const;

    // User'daki pure virtual fonksiyonlarin Student'a ozel halleri
    virtual std::string getRole() const;
    virtual void showMenu(Department& dept);
    virtual void printProperties() const;

private:
    int maxCredits; // donem icinde alinabilecek en yuksek toplam kredi
};
#endif