#ifndef LIBRARY_EXCEPTION_H
#define LIBRARY_EXCEPTION_H

#include <exception>
#include <string>

// base class for errors in our program
class LibraryException : public std::exception {
public:
    explicit LibraryException(const std::string& message);
    const char* what() const noexcept override;

protected:
    std::string message;
};

class DuplicateIdException : public LibraryException {
public:
    explicit DuplicateIdException(const std::string& message);
};

class ItemNotFoundException : public LibraryException {
public:
    explicit ItemNotFoundException(const std::string& message);
};

class UserNotFoundException : public LibraryException {
public:
    explicit UserNotFoundException(const std::string& message);
};

class BorrowException : public LibraryException {
public:
    explicit BorrowException(const std::string& message);
};

class FileIOException : public LibraryException {
public:
    explicit FileIOException(const std::string& message);
};

#endif
