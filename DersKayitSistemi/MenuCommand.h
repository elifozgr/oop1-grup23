// MenuCommand.h
// Command tasarim deseni: menudeki her secenek bu siniftan turetilen bir komut nesnesidir.Menu,komutun ne yaptigini bilmez;
// sadece getLabel() ile adini yazar ve secilince execute() cagirir.
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#ifndef MENUCOMMAND_H
#define MENUCOMMAND_H
#include <string>

class MenuCommand {
public:
    virtual ~MenuCommand();

    virtual std::string getLabel() const = 0; // menude gorunen yazi
    virtual void execute() = 0;               // secilince yapilacak islem
};
#endif