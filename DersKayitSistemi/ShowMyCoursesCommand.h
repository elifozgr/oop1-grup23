// ShowMyCoursesCommand.h
// Yazar  : Ceren Kokten
// Tarih  : 17/12/2026
// Aciklama: Ogretim elemani menusu: "Derslerimi goster" komutu (Command deseni).
#ifndef SHOWMYCOURSESCOMMAND_H
#define SHOWMYCOURSESCOMMAND_H

#include <string>
#include "MenuCommand.h"

class Department;
class Instructor;

class ShowMyCoursesCommand : public MenuCommand {
private:
    Department* department;   // ders bulma / listeleme islemleri icin (sahibi degiliz)
    Instructor* instructor;   // giris yapmis ogretim elemani (sahibi degiliz)

public:
    ShowMyCoursesCommand(Department* department, Instructor* instructor);
    std::string getLabel() const override;
    void execute() override;
};

#endif