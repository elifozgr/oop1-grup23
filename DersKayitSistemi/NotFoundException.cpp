// NotFoundException.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "NotFoundException.h"

NotFoundException::NotFoundException(const std::string& message)
    : AppException(message) {
}

NotFoundException::~NotFoundException() throw() {
}
