// Assessment.h
// Yazar: Berker OZER
// Tarih: 21.12.2026


#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>

class Assessment {
private:
    std::string name; 
    double weight;   

public:
    Assessment(const std::string& name, double weight);

    //virtual destructor
    virtual ~Assessment();

	//name donduren fonskiyon
    std::string getName() const;

	//weight donduren fonskiyon
    double getWeight() const;

	//pure virtual fonksiyon her alt sinif kendi max score'unu dondurmek zorunda
    virtual double getMaxScore() const = 0;

	//score'u validate eden fonksiyon
    virtual void validateScore(double score) const;

	//pure virtual fonksiyon her alt sinif kendi contribution'unu dondurmek zorunda
    virtual double contribution(double score) const = 0;

	// Varsayilan olarak asgari kosul yoktur, alt siniflar kendi kosullarini belirleyebilir
    virtual bool isPassing(double score) const;
};

#endif
