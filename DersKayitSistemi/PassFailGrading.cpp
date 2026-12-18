// PassFailGrading.cpp
// Yazan: Mehmet Furuncu
// Tarih: 17.12.2026

#include "PassFailGrading.h"
using namespace std;

string PassFailGrading::letterFor(double average, bool passed) const {
    // Ortalama >= 60.0 ve passed == true ise YT, aksi halde YZ dondurulur
    if (passed && average >= 60.0) {
        return "YT";
    }
    return "YZ";
}
