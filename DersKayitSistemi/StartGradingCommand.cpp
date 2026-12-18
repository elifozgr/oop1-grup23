// StartGradingCommand.cpp
// Yazar  : Ceren Kokten
// Tarih  : 17/12/2026
// Aciklama: Ogretim elemaninin sectigi dersin not girisini baslatir (Open -> Grading). Hatalar menu tarafindan yakalanir.
#include "StartGradingCommand.h"

#include <iostream>

#include "Department.h"
#include "Instructor.h"
#include "Course.h"
#include "InputHelper.h"

StartGradingCommand::StartGradingCommand(Department* department, Instructor* instructor)
    : department(department), instructor(instructor) {
}

std::string StartGradingCommand::getLabel() const {
    return "Not girisini baslat";
}

void StartGradingCommand::execute() {
    std::cout << "Ders kimligi: ";
    int courseID = InputHelper::readInt();
    // Ders bu ogretim elemaninin degilse findOwnCourse exception firlatir.
    Course* course = department->findOwnCourse(courseID, instructor->getID());
    course->startGrading();
    std::cout << course->getID() << " " << course->getName()
        << " dersi icin not girisi baslatildi.\n";
}