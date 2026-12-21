// RuleException.cpp
// Yazar: Berker
// Tarih: 21.12.2026

#include "RuleException.h"

RuleException::RuleException(const std::string& message)
    : AppException(message) {
}

RuleException::~RuleException() throw() {
}
