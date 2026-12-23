// ShowMyCoursesCommand.cpp
// Yazar: Ceren Kokten
// Tarih: 17/12/2026
// Aciklama: Ogretim elemaninin kendi derslerini ve degerlendirmelerini listeler. Hatalar menu tarafindan yakalanir.
#include "ShowMyCoursesCommand.h"

#include <iostream>

#include "Department.h"
#include "Instructor.h"
#include "Course.h"

using namespace std;

ShowMyCoursesCommand::ShowMyCoursesCommand(Department* department, Instructor* instructor)
    : department(department), instructor(instructor) {
}

string ShowMyCoursesCommand::getLabel() const {
    return "Derslerimi goster";
}

void ShowMyCoursesCommand::execute() {
    // Listeleme isini Department yapar; Course'a ait degerlendirme bilgisi de orada yazilir.
    department->printCoursesOfInstructor(instructor->getID());
}
