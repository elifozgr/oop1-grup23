// PassFailGrading.h
// Yeterli / Yetersiz (YT / YZ) notlandirma politikasi.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    // Ortalama en az 60.0 ve gecme durumu true ise YT, degilse YZ dondurur
    std::string letterFor(double average, bool passed) const override;
};

#endif
