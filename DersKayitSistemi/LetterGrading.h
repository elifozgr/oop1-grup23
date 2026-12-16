// LetterGrading.h
// Harf notu (AA-FF) notlandirma politikasi.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    // Gecme durumu ve iki ondaliga yuvarlanmis ortalamaya gore AA-FF harf notu uretir
    std::string letterFor(double average, bool passed) const override;
};

#endif
