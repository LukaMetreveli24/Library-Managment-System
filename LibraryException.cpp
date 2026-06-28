// LibraryException.cpp - error classes so we can throw and catch problems

#include "LibraryException.h"

LibraryException::LibraryException(const std::string& message) : message(message) {}

// returns the error message text
const char* LibraryException::what() const noexcept {
    return message.c_str();
}

DuplicateIdException::DuplicateIdException(const std::string& message) : LibraryException(message) {}

ItemNotFoundException::ItemNotFoundException(const std::string& message)
    : LibraryException(message) {}

UserNotFoundException::UserNotFoundException(const std::string& message)
    : LibraryException(message) {}

BorrowException::BorrowException(const std::string& message) : LibraryException(message) {}

FileIOException::FileIOException(const std::string& message) : LibraryException(message) {}
