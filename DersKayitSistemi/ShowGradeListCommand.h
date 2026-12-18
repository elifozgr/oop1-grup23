//ShowGradeListCommand.h
// Yazar: Ceren Kokten
// Tarih: 18/12/2026
// Aciklama: Ogretim elemani menusu "not listesini goster" komutu (Command deseni).
#ifndef SHOWGRADELISTCOMMAND_H
#define SHOWGRADELISTCOMMAND_H

#include <string>
#include "MenuCommand.h"

class Department;
class Instructor;

class ShowGradeListCommand : public MenuCommand {
private:
    Department* department;   // ders bulma / listeleme islemleri icin
    Instructor* instructor;   // giris yapmis ogretim elemani

public:
    ShowGradeListCommand(Department* department, Instructor* instructor);
    std::string getLabel() const override;
    void execute() override;
};

#endif
