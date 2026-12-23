// Project.h
// Yazar: Berker
// Tarih: 21.12.2026
// Aciklama: 100 uzerinden notlandirilan, istege bagli ek puani (bonus) olan proje.
//           Gecerli notlar 0 ile 100 + bonusLimit arasindadir.

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;   // istege bagli ozellikler icin verilebilecek ek puan

public:
    // bonusLimit < 0 ise RuleException firlatir
    Project(const std::string& name, double weight, double bonusLimit = 0);
    ~Project();

    double getBonusLimit() const;

    virtual double getMaxScore() const;                // 100 + bonusLimit
    virtual double contribution(double score) const;   // weight * score / 100
};

#endif
