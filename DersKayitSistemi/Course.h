//Course.h
//Yazan: Ceren Kokten
//Tarih: 17/12/2026
//Donem icinde acilan dersi temsil eder.
//Kayit, degerlendirme, durum gecisleri ve not girisi bu classta korunur.
#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "CourseStatus.h"

class Student;
class Instuctor;
class Assessment;
class Enrollment;
class GradingPolicy;

class Course {
private:
	int courseId; //dersin kimligi
	std::string name; //dersin adi
	int credit;//dersin kredisi
	int capacity;// ogrenci kontenjani
	Instructor* instructor; //dersi veren ogretim elemani
	std::vector<Assessment> assessments;//degerlendirmeler
	std::vector<Enrollment> enrollments;//kayitli ogrenciler
	GradingPolicy* policy;//notlandirma
	CourseStatus status;
	
	//Verilen numarali ogrencinin kaydini dondurur; yoksa nullptr dondurur.
	Enrollment* findEnrollment(int studentID) const;
	
	// Ham pointer sahibi oldugumuz icin kopyalama yasak.
	Course(const Course&) = delete;
	Course& operator=(const Course&) = delete;


public:
	Course(int courseId, const std::string& name, int credit, int capacity, Instructor* instructor);
	~Course();

	//metodlar
	int getID() const;	//dersib kimligi (courseID)
	void addAssessment(Assessment* a);	 //CourseStatus:open (toplam agirlik 100u asamaz)
	void setPolicy(GradingPolicy* p);	//CourseStatus:open
	void enroll(Student* s);	//CourseStatus: open(kontenjan ve tekrar kayit denetimi)
	void drop(int studentID);
	void startGrading();	//CourseStatus: open -> grading
	void enterScore(int studentID, int index, double score);//indeks = 0
	void finalizeGrades();	//CourseStatus: grading -> finalized
	void printGradeList() const;
	void printProperties() const;	//dersin ozelliklerini gosterir
	
	int getInstructorId() const;
	bool isEnrolled(int studentID) const;
	double totalWeight() const;
	void printAssessments() const;      // numaralar 1'den baslar (menude gosterim icin)
	void printStudentResult(int studentID) const;

	// --- Rutin getter'lar ---
	int getCourseID() const;
	const std::string& getName() const;
	int getCredits() const;
	CourseStatus getStatus() const;
};


#endif

