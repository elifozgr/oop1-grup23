// Exam.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "Exam.h"
#include "RuleException.h"

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0 || minScore > 100) {
        throw RuleException("Sinav icin minScore 0 ile 100 arasinda olmalidir: " + name);
    }
}

Exam::~Exam() {
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100;
}

double Exam::contribution(double score) const {
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const {
    // Sadece alt sinirin altindaki notlar basarisiz sayilir
    return score >= minScore;
}
