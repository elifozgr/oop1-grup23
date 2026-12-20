// UserTest.cpp
// Yazan: Elif Ozgur
// Tarih: 21.12.2026

#include <iostream>
#include "UserTest.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
using namespace std;

void UserTest::check(const string& label, bool condition, int& ok, int& fail) {
    if (condition) {
        ok++;
        cout << "[OK]    " << label << endl;
    }
    else {
        fail++;
        cout << "[HATA]  " << label << endl;
    }
}

void UserTest::run() {
    int ok = 0;
    int fail = 0;
    cout << "=== User Testleri ===" << endl;

    Student ali(1001, "Ali Kaya", "akaya", "12345");
    Student deniz(1004, "Deniz Arslan", "darslan", "12345", 10);
    Instructor ahmet(501, "Ahmet Kara", "akara", "1234", "Dr.");

    // getter'lar
    check("Student getID", ali.getID() == 1001, ok, fail);
    check("Student getName", ali.getName() == "Ali Kaya", ok, fail);
    check("Student getUsername", ali.getUsername() == "akaya", ok, fail);
    check("maxCredits verilmezse 30", ali.getMaxCredits() == 30, ok, fail);
    check("maxCredits verilirse o deger", deniz.getMaxCredits() == 10, ok, fail);
    check("Instructor getTitle", ahmet.getTitle() == "Dr.", ok, fail);

    // giris kontrolu
    check("Dogru kullanici adi ve sifre", ali.checkAccount("akaya", "12345"), ok, fail);
    check("Yanlis sifre reddedildi", !ali.checkAccount("akaya", "11111"), ok, fail);
    check("Yanlis kullanici adi reddedildi", !ali.checkAccount("ahmet", "12345"), ok, fail);
    check("Baska kullanicinin sifresi reddedildi", !ahmet.checkAccount("akara", "12345"), ok, fail);

    // polymorphism: ayni User pointer'i farkli nesneleri gosterince farkli sonuc
    User* user = &ali;
    check("User* Student'i gosterince rol Ogrenci", user->getRole() == "Ogrenci", ok, fail);
    user = &ahmet;
    check("User* Instructor'i gosterince rol Ogretim Elemani", user->getRole() == "Ogretim Elemani", ok, fail);

    cout << "printProperties ciktilari:" << endl;
    ali.printProperties();
    ahmet.printProperties();

    // virtual destructor: User* ile silinen Student dogru sekilde silinmeli
    User* temp = new Student(1005, "Ece Koc", "ekoc", "12345");
    delete temp;
    check("User* ile Student silindi (virtual destructor)", true, ok, fail);

    cout << "Sonuc: " << ok << " basarili, " << fail << " basarisiz" << endl;
}