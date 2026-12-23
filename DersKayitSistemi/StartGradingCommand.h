// StartGradingCommand.h
// Yazar  : Ceren Kokten
// Tarih  : 17/12/2026
// Aciklama: Ogretim elemani menusu: "Not girisini baslat" komutu (Command deseni)
#ifndef STARTGRADINGCOMMAND_H
#define STARTGRADINGCOMMAND_H

#include <string>
#include "MenuCommand.h"

class Department;
class Instructor;

class StartGradingCommand : public MenuCommand {
private:
    Department* department;   // ders bulma / listeleme islemleri icin 
    Instructor* instructor;   // giris yapmis ogretim elemani 

public:
    StartGradingCommand(Department* department, Instructor* instructor);
    std::string getLabel() const override;
    void execute() override;
};

#endif
