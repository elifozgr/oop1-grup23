// Homework.h
// Yazar: Berker OZER
// Tarih: 21.12.2026
// Aciklama: maxScore uzerinden notlandirilan odev (ornegin 10 uzerinden).

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;   // odevin en yuksek notu

public:
    // maxScore <= 0 ise RuleException firlatir
    Homework(const std::string& name, double weight, double maxScore);
    ~Homework();

    virtual double getMaxScore() const;
    virtual double contribution(double score) const;   // weight * score / maxScore
};

#endif
