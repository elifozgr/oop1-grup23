// AddAssessmentCommand.h
// Yazar: Berker OZER
// Tarih: 21.12.2026

//
//   MenuCommand: virtual std::string getLabel() const = 0; virtual void execute() = 0;
//   InputHelper (static): readInt(prompt), readDouble(prompt), readLine(prompt)
//   Department::findOwnCourse(courseID, instructorID), Department::printCoursesOfInstructor(id)
//   Instructor::getID()
//   Imzalar farkliysa sadece bu iki dosyadaki ilgili satirlar guncellenir.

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
