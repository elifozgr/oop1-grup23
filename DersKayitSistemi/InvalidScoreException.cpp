// InvalidScoreException.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "InvalidScoreException.h"

InvalidScoreException::InvalidScoreException(const std::string& message)
    : AppException(message) {
}

InvalidScoreException::~InvalidScoreException() throw() {
}
