// EnrollCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Ogrencinin bir derse kaydolmasini saglayan menu komutu.

#ifndef ENROLLCOMMAND_H
#define ENROLLCOMMAND_H
#include "MenuCommand.h"

class Department;
class Student;

class EnrollCommand : public MenuCommand {
public:
    EnrollCommand(Department* dept, Student* student);
    std::string getLabel() const override;
    void execute() override;

private:
    Department* dept;
    Student* student;
};
#endif