// UserTest.h
// User, Student ve Instructor siniflarinin test programi.
// Yazan: Elif Ozgur
// Tarih: 21.12.2026

#ifndef USERTEST_H
#define USERTEST_H
#include <string>

class UserTest {
public:
    static void run();

private:
    // kosul dogruysa [OK],yanlissa [HATA] yazar ve sayaci arttirir
    static void check(const std::string& label, bool condition, int& ok, int& fail);
};
#endif