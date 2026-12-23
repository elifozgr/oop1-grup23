// AddAssessmentCommand.h
// Yazar: Berker OZER
// Tarih: 21.12.2026

#ifndef ADDASSESSMENTCOMMAND_H
#define ADDASSESSMENTCOMMAND_H

#include "MenuCommand.h"
#include <string>

class Department;
class Instructor;

class AddAssessmentCommand : public MenuCommand {
private:
    Department* dept;
    Instructor* instructor;   // komutu calistiran ogretim elemani

public:
    AddAssessmentCommand(Department& dept, Instructor& instructor);
    ~AddAssessmentCommand();

    virtual std::string getLabel() const;
    virtual void execute();
};

#endif
