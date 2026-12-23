// Menu.h
// Yazan: Elif Ozgur
// Tarih: 23.12.2026
// Aciklama: Komutlari (MenuCommand) numarali liste olarak gosterir,secilen komutu calistirir ve hatalari yakalar.

#ifndef MENU_H
#define MENU_H
#include <string>
#include <vector>

class MenuCommand;

class Menu {
public:
    Menu(const std::string& title);
    ~Menu();

    void addCommand(MenuCommand* command);
    void run();

private:
    std::string title;
    std::vector<MenuCommand*> commands;
};
#endif