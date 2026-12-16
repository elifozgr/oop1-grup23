// User.cpp
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#include "User.h"
using namespace std;

User::User(int id, const string& userName, const string& user, const string& pass)
    : userID(id), name(userName), username(user), password(pass) {}

User::~User() {}

int User::getID() const {
    return userID;
}

string User::getName() const {
    return name;
}

string User::getUsername() const {
    return username;
}

// kullanici adi ve sifre ikisi de tutuyorsa true
bool User::checkAccount(const string& user, const string& pass) const {
    return username == user && password == pass;
}