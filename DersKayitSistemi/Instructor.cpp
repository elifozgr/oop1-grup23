// Instructor.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include <iostream>
#include "Instructor.h"
using namespace std;

Instructor::Instructor(int id, const string& name, const string& username, const string& password, const string& academicTitle)
    : User(id, name, username, password), title(academicTitle) {
}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Ogretim Elemani";
}

void Instructor::showMenu(Department& dept) {
    // GECICI: menu komutlari hazir olunca burasi doldurulacak
    cout << "Ogretim elemani menusu henuz hazir degil." << endl;
}

void Instructor::printProperties() const {
    cout << getID() << " " << title << " " << getName() << " (" << getRole() << ")" << endl;
}