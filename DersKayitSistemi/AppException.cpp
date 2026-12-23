// AppException.cpp
// Yazar: Berker OZER
// Tarih: 21.12.2026

#include "AppException.h"

AppException::AppException(const std::string& message)
    : std::runtime_error(message) {
}

AppException::~AppException() throw() {
}
