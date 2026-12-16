// Enrollment.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "Enrollment.h"
#include "Student.h"
#include "Assessment.h"
#include "Exceptions.h"
#include <cmath>

Enrollment::Enrollment(Student* student)
    : student(student), average(0.0), letterGrade("") {
}

void Enrollment::setScore(int index, double score) {
    if (index < 0) {
        throw RuleException("Gecersiz degerlendirme indeksi.");
    }

    // Indeks mevcut boyutu asiyorsa eksik elemanlari 0.0 ile doldur
    if (static_cast<size_t>(index) >= scores.size()) {
        scores.resize(static_cast<size_t>(index) + 1, 0.0);
    }
    scores[static_cast<size_t>(index)] = score;
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    double total = 0.0;

    // Her degerlendirmenin katkisini hesapla; girilmemis notlari 0.0 say
    for (size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] != nullptr) {
            double score = (i < scores.size()) ? scores[i] : 0.0;
            total += assessments[i]->contribution(score);
        }
    }

    // Toplam 100.0 degerini asarsa 100.0 ile sinirla
    if (total > 100.0) {
        total = 100.0;
    }

    // Iki ondalik basamaga yuvarla ve kaydet
    average = std::round(total * 100.0) / 100.0;
    return average;
}

void Enrollment::setLetterGrade(const std::string& g) {
    letterGrade = g;
}

Student* Enrollment::getStudent() const {
    return student;
}

void Enrollment::setStudent(Student* s) {
    student = s;
}

const std::vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getScore(int index) const {
    if (index < 0 || static_cast<size_t>(index) >= scores.size()) {
        return 0.0;
    }
    return scores[static_cast<size_t>(index)];
}

double Enrollment::getAverage() const {
    return average;
}

void Enrollment::setAverage(double avg) {
    average = avg;
}

std::string Enrollment::getLetterGrade() const {
    return letterGrade;
}
