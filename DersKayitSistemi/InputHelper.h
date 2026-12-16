// InputHelper.h
// Klavyeden guvenli sayi ve metin okumak icin yardimci sinif.
// Fonksiyonlar static oldugu icin nesne olusturmadan kullanilir.
// Yazan: Elif Ozgur
// Tarih: 16.12.2026

#ifndef INPUTHELPER_H
#define INPUTHELPER_H
#include <string>

class InputHelper {
public:
    static int readInt(const std::string& prompt);
    static double readDouble(const std::string& prompt);
    static std::string readLine(const std::string& prompt);
};
#endif