// Instructor.h
// Ders veren kullanici.Yalnizca kendi dersleri uzerinde islem yapabilir.
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H
#include "User.h"

class Instructor : public User {
public:
    Instructor(int instructorID, const std::string& name, const std::string& username, const std::string& password, const std::string& title);

    std::string getTitle() const;

    virtual std::string getRole() const;
    virtual void showMenu(Department& dept);
    virtual void printProperties() const;

private:
    std::string title; // akademik unvan
};
#endif