// FinalizeGradesCommand.h
// Ogretim elemaninin kendi dersinin notlarini kesinlestiren menu komutu.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef FINALIZEGRADESCOMMAND_H
#define FINALIZEGRADESCOMMAND_H

#include "MenuCommand.h"
#include <string>

class Department;
class Instructor;

class FinalizeGradesCommand : public MenuCommand {
public:
    FinalizeGradesCommand(Department& dept, int instructorID);
    FinalizeGradesCommand(Department& dept, Instructor* instructor);

    std::string getLabel() const override;
    void execute() override;

private:
    Department& dept;
    int instructorID;
};

#endif
