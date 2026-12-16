// User.h
// Sisteme giris yapan kullanicilar icin abstract base class.
// Student ve Instructor bu siniftan turetilir.
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#ifndef USER_H
#define USER_H
#include <string>

class Department; // showMenu parametresi icin,sadece referans kullanildigi icin yeterli

class User {
public:
    User(int userID, const std::string& name, const std::string& username, const std::string& password);
    virtual ~User();

    int getID() const;
    std::string getName() const;
    std::string getUsername() const;
    bool checkAccount(const std::string& user, const std::string& pass) const;

    // alt siniflarin yazmak zorunda oldugu fonksiyonlar
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;

private:
    int userID;
    std::string name;
    std::string username;
    std::string password;
};
#endif