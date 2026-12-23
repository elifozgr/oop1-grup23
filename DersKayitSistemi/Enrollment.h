// Enrollment.h
// Bir ogrencinin bir dersteki kayit bilgilerini, notlarini, ortalamasini
// ve harf notunu tutan sinif.
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>

class Student;
class Assessment;

class Enrollment {
public:
    explicit Enrollment(Student* student = nullptr);

    // Belirtilen degerlendirme indeksine not atar
    void setScore(int index, double score);

    // Degerlendirmelerin katkilarini toplayip iki ondaliga yuvarlayarak ortalamayi hesaplar
    double calculateAverage(const std::vector<Assessment*>& assessments);

    // Harf notunu gunceller
    void setLetterGrade(const std::string& g);

    // Getter ve setter metotlari
    Student* getStudent() const;
    void setStudent(Student* s);

    const std::vector<double>& getScores() const;
    double getScore(int index) const;

    double getAverage() const;
    void setAverage(double avg);

    std::string getLetterGrade() const;

private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;
};

#endif
