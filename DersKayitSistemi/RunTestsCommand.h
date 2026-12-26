// RunTestsCommand.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Grubun butun test siniflarini sirayla calistiran menu komutu.

#ifndef RUNTESTSCOMMAND_H
#define RUNTESTSCOMMAND_H
#include "MenuCommand.h"

class RunTestsCommand : public MenuCommand {
public:
    std::string getLabel() const override;
    void execute() override;
};
#endif