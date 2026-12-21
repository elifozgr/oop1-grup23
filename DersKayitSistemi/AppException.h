// AppException.h
// Yazar: Berker OZER
// Tarih: 21.12.2026

#ifndef APPEXCEPTION_H
#define APPEXCEPTION_H

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error {
public:
    explicit AppException(const std::string& message);
    virtual ~AppException() throw();
};

#endif
