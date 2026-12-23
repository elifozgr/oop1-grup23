// InvalidScoreException.h
// Yazar: Berker OZER
// Tarih: 21.12.2026

#ifndef INVALIDSCOREEXCEPTION_H
#define INVALIDSCOREEXCEPTION_H

#include "AppException.h"

class InvalidScoreException : public AppException {
public:
    explicit InvalidScoreException(const std::string& message);
    virtual ~InvalidScoreException() throw();
};

#endif
