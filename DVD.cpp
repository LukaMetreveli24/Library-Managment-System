// DVD.cpp - dvd item, 1.00 GEL late fee per day

#include "DVD.h"

DVD::DVD(int id, const std::string& title, const std::string& director, int year,
         int durationMinutes, const std::string& ageRating)
    : LibraryItem(id, title, director, year),
      durationMinutes(durationMinutes),
      ageRating(ageRating) {
    if (!isValidPositiveInt(durationMinutes)) {
        throw std::invalid_argument("Duration must be a positive number.");
    }
    if (!isValidTitle(ageRating)) {
        throw std::invalid_argument("Age rating cannot be empty.");
    }
}

void DVD::display() const {
    std::cout << *this << '\n'
              << "  Details: Duration: " << durationMinutes << " min | Age Rating: "
              << ageRating << std::endl;
}

std::string DVD::getType() const { return "DVD"; }

void DVD::saveToFile(std::ofstream& out) const {
    out << "[DVD]\n";
    out << "ID: " << id << '\n';
    out << "Title: " << title << '\n';
    out << "Director: " << creator << '\n';
    out << "Year: " << publicationYear << '\n';
    out << "Duration: " << durationMinutes << '\n';
    out << "Age Rating: " << ageRating << '\n';
    out << "Status: " << (available ? "Available" : "Borrowed") << '\n';
    out << "Late fee per day: 1.00 GEL\n";
    if (!available) {
        out << "Borrower: " << borrowerName << '\n';
        out << "Borrower ID: " << borrowerId << '\n';
        out << "Borrow Date: " << borrowDate.toString() << '\n';
        out << "Due Date: " << dueDate.toString() << '\n';
    }
    out << '\n';
}

double DVD::calculateLateFee(int overdueDays) const {
    return overdueDays * 1.00;
}
