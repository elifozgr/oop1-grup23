// Homework.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "Homework.h"
#include "RuleException.h"

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    // maxScore'a bolunecegi icin 0'dan buyuk olmali
    if (maxScore <= 0) {
        throw RuleException("Odev icin maxScore 0'dan buyuk olmalidir: " + name);
    }
}

Homework::~Homework() {
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    return getWeight() * score / maxScore;
}
