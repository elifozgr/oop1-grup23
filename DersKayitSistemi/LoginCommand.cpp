// LoginCommand.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "LoginCommand.h"
#include "Department.h"
#include "User.h"
#include "InputHelper.h"
#include <iostream>
using namespace std;

LoginCommand::LoginCommand(Department* dept) {
    this->dept = dept;
}

string LoginCommand::getLabel() const {
    return "Giris yap";
}

void LoginCommand::execute() {
    string username = InputHelper::readLine("Kullanici adi: ");
    string password = InputHelper::readLine("Sifre: ");

    // Bilgiler yanlissa login NotFoundException firlatir,Menu hatayi yazar
    User* user = dept->login(username, password);
    cout << "Hos geldiniz, " << user->getName() << " (" << user->getRole() << ")" << endl;

    // Polimorphism: kullanici ogrenciyse Student::showMenu,ogretim elemaniysa Instructor::showMenu calisir
    user->showMenu(*dept);
    cout << "Cikis yapildi." << endl;
}