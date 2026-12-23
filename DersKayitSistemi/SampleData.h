// SampleData.h
// Yazar: Berker OZER
// Tarih: 21.12.2026

#ifndef SAMPLEDATA_H
#define SAMPLEDATA_H

class Department;

class SampleData {
public:
    // Verilen bolumu ornek verilerle doldurur
    static void load(Department& dept);
};

#endif
