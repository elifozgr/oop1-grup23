// RuleException.h
// Yazar: Berker OZER
// Tarih: 21.12.2026


#ifndef RULEEXCEPTION_H
#define RULEEXCEPTION_H

#include "AppException.h"

class RuleException : public AppException {
public:
    explicit RuleException(const std::string& message);
    virtual ~RuleException() throw();
};

#endif
