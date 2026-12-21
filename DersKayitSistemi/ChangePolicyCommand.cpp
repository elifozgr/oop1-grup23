// ChangePolicyCommand.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "ChangePolicyCommand.h"
#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "RuleException.h"
#include <iostream>
using namespace std;

ChangePolicyCommand::ChangePolicyCommand(Department& dept, int instructorID)
    : dept(dept), instructorID(instructorID) {
}

ChangePolicyCommand::ChangePolicyCommand(Department& dept, Instructor* instructor)
    : dept(dept), instructorID(instructor != nullptr ? instructor->getID() : -1) {
}

string ChangePolicyCommand::getLabel() const {
    return "Notlandirma politikasini degistir";
}

void ChangePolicyCommand::execute() {
    // Kullanicidan ders ID'si alinir ve yetki kontrolu yapilir
    int courseID = InputHelper::readInt("Politikasi degistirilecek ders ID: ");
    Course* course = dept.findOwnCourse(courseID, instructorID);

    // Yeni politika secimi istenir
    cout << "Notlandirma Politikalari:" << endl;
    cout << "1. Harf Notu (AA-FF)" << endl;
    cout << "2. Gecti/Kaldi (YT/YZ)" << endl;

    int choice = InputHelper::readInt("Seciminiz (1-2): ");
    GradingPolicy* newPolicy = nullptr;
    if (choice == 1) {
        newPolicy = new LetterGrading();
    } else if (choice == 2) {
        newPolicy = new PassFailGrading();
    } else {
        throw RuleException("Gecersiz politika secimi.");
    }

    // setPolicy hata firlatirsa bellek sizintisini onlemek icin yeni politika silinir
    try {
        course->setPolicy(newPolicy);
    } catch (...) {
        delete newPolicy;
        throw;
    }

    if (choice == 1) {
        cout << "Notlandirma politikasi Harf Notu (AA-FF) olarak guncellendi." << endl;
    } else {
        cout << "Notlandirma politikasi Gecti/Kaldi (YT/YZ) olarak guncellendi." << endl;
    }
}
