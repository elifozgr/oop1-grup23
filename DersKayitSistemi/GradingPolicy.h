// GradingPolicy.h
// Strategy tasarim deseni: notlandirma politikalari icin abstract base class.
// LetterGrading ve PassFailGrading bu siniftan turetilir.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy() = default;

    // Verilen ortalama ve gecme durumuna gore harf notu / sonuc dondurur
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
