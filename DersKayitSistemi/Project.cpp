// Project.cpp
// Yazar: Berker
// Tarih: 21.12.2026

#include "Project.h"
#include "RuleException.h"

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0) {
        throw RuleException("Proje icin bonusLimit negatif olamaz: " + name);
    }
}

Project::~Project() {
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100 + bonusLimit;
}

double Project::contribution(double score) const {
    // Bonus puan da 100 uzerinden hesaplanir; ortalama zaten en fazla 100 alinir (Course tarafinda)
    return getWeight() * score / 100.0;
}
