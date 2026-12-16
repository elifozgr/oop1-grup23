// ChangePolicyCommand.h
// Ogretim elemaninin kendi dersinin notlandirma politikasini degistiren menu komutu.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef CHANGEPOLICYCOMMAND_H
#define CHANGEPOLICYCOMMAND_H

#include "MenuCommand.h"
#include <string>

class Department;
class Instructor;

class ChangePolicyCommand : public MenuCommand {
public:
    ChangePolicyCommand(Department& dept, int instructorID);
    ChangePolicyCommand(Department& dept, Instructor* instructor);

    std::string getLabel() const override;
    void execute() override;

private:
    Department& dept;
    int instructorID;
};

#endif
