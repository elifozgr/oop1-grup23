// EnterScoreCommand.h
//Yazar: Ceren Kokten
//Tarih:17/12/2026
//Ogretim elemani menusu "not gir" komutu(command deseni)

#ifndef ENTERSCORECOMMAND_H
#define ENTERSCORECOMMAND_H

#include <string>
#include "MenuCommand.h"

class Department;
class Instructor;

class EnterScoreCommand :public MenuCommand {
private:
	Department* department; //ders bulma ve listeleme islemleri
	Instructor* instructor; //giris yapan ogretim elemani

public:
	EnterScoreCommand(Department* department, Instructor* instructor);
	std::string getLabel() const override;
	void execute() override;
};

#endif