// ShowMyGradesCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Ogrencinin kayitli oldugu dersleri ve notlarini gosteren menu komutu.

#ifndef SHOWMYGRADESCOMMAND_H
#define SHOWMYGRADESCOMMAND_H
#include "MenuCommand.h"

class Department;
class Student;

class ShowMyGradesCommand : public MenuCommand {
public:
    ShowMyGradesCommand(Department* dept, Student* student);
    std::string getLabel() const override;
    void execute() override;

private:
    Department* dept;
    Student* student;
};
#endif