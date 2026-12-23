// NotFoundException.h
// Yazar: Berker OZER
// Tarih: 21.12.2026


#ifndef NOTFOUNDEXCEPTION_H
#define NOTFOUNDEXCEPTION_H

#include "AppException.h"

class NotFoundException : public AppException {
public:
    explicit NotFoundException(const std::string& message);
    virtual ~NotFoundException() throw();
};

#endif
