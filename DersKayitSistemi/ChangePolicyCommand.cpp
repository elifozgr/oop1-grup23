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
#include "Exceptions.h"
#include <iostream>

ChangePolicyCommand::ChangePolicyCommand(Department& dept, int instructorID)
    : dept(dept), instructorID(instructorID) {
}

ChangePolicyCommand::ChangePolicyCommand(Department& dept, Instructor* instructor)
    : dept(dept), instructorID(instructor != nullptr ? instructor->getID() : -1) {
}

std::string ChangePolicyCommand::getLabel() const {
    return "Notlandirma politikasini degistir";
}

void ChangePolicyCommand::execute() {
    // Kullanicidan ders ID'si alinir ve yetki kontrolu yapilir
    int courseID = InputHelper::readInt("Politikasi degistirilecek ders ID: ");
    Course* course = dept.findOwnCourse(courseID, instructorID);

    // Yeni politika secimi istenir
    std::cout << "Notlandirma Politikalari:" << std::endl;
    std::cout << "1. Harf Notu (AA-FF)" << std::endl;
    std::cout << "2. Gecti/Kaldi (YT/YZ)" << std::endl;

    int choice = InputHelper::readInt("Seciminiz (1-2): ");
    if (choice == 1) {
        course->setPolicy(new LetterGrading());
        std::cout << "Notlandirma politikasi Harf Notu (AA-FF) olarak guncellendi." << std::endl;
    } else if (choice == 2) {
        course->setPolicy(new PassFailGrading());
        std::cout << "Notlandirma politikasi Gecti/Kaldi (YT/YZ) olarak guncellendi." << std::endl;
    } else {
        throw RuleException("Gecersiz politika secimi.");
    }
}
