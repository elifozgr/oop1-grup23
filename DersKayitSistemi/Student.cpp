// Student.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include <iostream>
#include "Student.h"
using namespace std;

// once taban sinif User'in constructor'i cagrilir
Student::Student(int id, const string& name, const string& username, const string& password, int credits)
    : User(id, name, username, password), maxCredits(credits) {
}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Ogrenci";
}

void Student::showMenu(Department& dept) {
    // GECICI: menu komutlari hazir olunca burasi doldurulacak
    cout << "Ogrenci menusu henuz hazir degil." << endl;
}

void Student::printProperties() const {
    cout << getID() << " " << getName() << " (" << getRole() << ", en fazla " << maxCredits << " kredi)" << endl;
}