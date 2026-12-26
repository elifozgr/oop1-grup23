// DropCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Ogrencinin kayitli oldugu bir dersten cikmasini saglayan menu komutu.

#ifndef DROPCOMMAND_H
#define DROPCOMMAND_H
#include "MenuCommand.h"

class Department;
class Student;

class DropCommand : public MenuCommand {
public:
    DropCommand(Department* dept, Student* student);
    std::string getLabel() const override;
    void execute() override;

private:
    Department* dept;
    Student* student;
};
#endif