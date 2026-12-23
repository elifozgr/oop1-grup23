// ListCoursesCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Bolumdeki butun dersleri listeleyen menu komutu.

#ifndef LISTCOURSESCOMMAND_H
#define LISTCOURSESCOMMAND_H
#include "MenuCommand.h"

class Department;

class ListCoursesCommand : public MenuCommand {
public:
    ListCoursesCommand(Department* dept);
    std::string getLabel() const override;
    void execute() override;

private:
    Department* dept;
};
#endif