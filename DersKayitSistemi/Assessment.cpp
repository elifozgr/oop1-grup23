// Assessment.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "Assessment.h"
#include "RuleException.h"
#include "InvalidScoreException.h"
#include <sstream>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    // Kural: agirlik 0'dan buyuk olmali
    if (weight <= 0) {
        throw RuleException("Degerlendirme agirligi 0'dan buyuk olmalidir: " + name);
    }
}

Assessment::~Assessment() {
}

std::string Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}

void Assessment::validateScore(double score) const {
    // getMaxScore() virtual oldugu icin her alt sinifin kendi siniri kullanilir (polymorphism)
    double maxScore = getMaxScore();
    if (score < 0 || score > maxScore) {
        std::ostringstream oss;
        oss << "Gecersiz not (" << score << "): " << name
            << " icin not 0 ile " << maxScore << " arasinda olmalidir.";
        throw InvalidScoreException(oss.str());
    }
}

bool Assessment::isPassing(double /*score*/) const {
	// Varsayilan olarak asgari kosul yoktur alt siniflar kendi kosullarini belirleyebilir
    return true;
}
