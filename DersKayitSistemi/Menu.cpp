// Menu.cpp
// Yazan: Elif Ozgur
// Tarih: 23.12.2026

#include "Menu.h"
#include "MenuCommand.h"
#include "InputHelper.h"
#include "AppException.h"
#include <iostream>
using namespace std;

Menu::Menu(const string& title) {
    this->title = title;
}

// Menu komutlarin sahibi oldugu icin onlari da siler
Menu::~Menu() {
    for (size_t i = 0; i < commands.size(); i++) {
        delete commands[i];
    }
}

void Menu::addCommand(MenuCommand* command) {
    commands.push_back(command);
}

void Menu::run() {
    while (true) {
        cout << endl << "===== " << title << " =====" << endl;
        for (size_t i = 0; i < commands.size(); i++) {
            cout << i + 1 << ". " << commands[i]->getLabel() << endl;
        }
        cout << "0. Geri / Cikis" << endl;

        int choice = InputHelper::readInt("Seciminiz: ");

        if (choice == 0) {
            return;
        }
        if (choice < 0 || choice >(int)commands.size()) {
            cout << "Gecersiz secim." << endl;
            continue;
        }

        // Komutlar kural ihlalinde exception firlatir,hata mesaji burada yazilir
        try {
            commands[choice - 1]->execute();
        }
        catch (const AppException& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}