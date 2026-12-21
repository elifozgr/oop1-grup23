// SampleData.h
// Yazar: Berker OZER
// Tarih: 21.12.2026
// Aciklama: Uygulama acilisinda Department nesnesini ornek verilerle doldurur:
//           2 ogretim elemani, 5 ogrenci, 4 ders. Her ders en az 3 degerlendirmeye sahiptir;
//           Exam, Homework ve Project ile LetterGrading ve PassFailGrading en az bir kez kullanilir.
//
//   Department::addUser(User*), Department::addCourse(Course*)
//   Student(userID, name, username, password, maxCredits)
//   Instructor(userID, name, username, password, title)
//   Course(courseID, name, credits, capacity, Instructor*)

#ifndef SAMPLEDATA_H
#define SAMPLEDATA_H

class Department;

class SampleData {
public:
    // Verilen bolumu ornek verilerle doldurur
    static void load(Department& dept);
};

#endif
