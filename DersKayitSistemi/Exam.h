// Exam.h
// Yazar: Berker OZER
// Tarih: 21.12.2026
// Aciklama: 100 uzerinden notlandirilan sinav. Gecmek icin alinmasi gereken
//           en dusuk not (minScore) tanimlanabilir.

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;   // dersi gecmek icin bu sinavdan alinmasi gereken en dusuk not (yoksa 0)

public:
    // minScore 0-100 disindaysa RuleException firlatir
    Exam(const std::string& name, double weight, double minScore = 0);
    ~Exam();

    double getMinScore() const;

    virtual double getMaxScore() const;
    virtual double contribution(double score) const;   // weight * score / 100
    virtual bool isPassing(double score) const;        // score >= minScore
};

#endif
