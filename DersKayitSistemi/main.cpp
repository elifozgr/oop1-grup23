// main.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Ornek verileri yukler ve ana menuyu baslatir.

#include "Department.h"
#include "SampleData.h"
#include "Menu.h"
#include "LoginCommand.h"
#include "ListCoursesCommand.h"
#include "RunTestsCommand.h"
#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "Turkish");

    Department dept("Bilgisayar Muhendisligi");
    SampleData::load(dept);

    Menu mainMenu("Ders Kayit ve Not Sistemi");
    mainMenu.addCommand(new LoginCommand(&dept));
    mainMenu.addCommand(new ListCoursesCommand(&dept));
    mainMenu.addCommand(new RunTestsCommand());
    mainMenu.run();

    cout << "Program sonlandi." << endl;
    return 0;
}