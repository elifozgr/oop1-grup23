// LoginCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Kullanici adi ve sifre ile giris yapip kullanicinin rolune gore menusunu acan komut.

#ifndef LOGINCOMMAND_H
#define LOGINCOMMAND_H
#include "MenuCommand.h"

class Department;

class LoginCommand : public MenuCommand {
public:
    LoginCommand(Department* dept);
    std::string getLabel() const override;
    void execute() override;

private:
    Department* dept;
};
#endif