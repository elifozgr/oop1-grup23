// InputHelper.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include <iostream>
#include "InputHelper.h"
using namespace std;

// sayi yerine harf girilirse uyari verip tekrar sorar
int InputHelper::readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Gecersiz giris,lutfen bir sayi giriniz: ";
        cin.clear();             // cin'in hata durumunu temizler
        cin.ignore(100, '\n');  // hatali satiri atlar
    }
    cin.ignore(100, '\n');  // sayidan sonra kalan enter'i temizler
    return value;
}

double InputHelper::readDouble(const string& prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value))
    {
        cout << "Gecersiz giris,lutfen bir sayi giriniz: ";
        cin.clear();
        cin.ignore(100, '\n');
    }
    cin.ignore(100, '\n');
    return value;
}

// bosluklu metin okur
string InputHelper::readLine(const string& prompt) {
    string line;
    cout << prompt;
    getline(cin, line);
    return line;
}