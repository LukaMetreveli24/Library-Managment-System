// Magazine.cpp - magazine item, 0.30 GEL late fee per day

#include "Magazine.h"

Magazine::Magazine(int id, const std::string& title, const std::string& publisher, int year,
                   int issueNumber, const std::string& month)
    : LibraryItem(id, title, publisher, year), issueNumber(issueNumber), month(month) {
    if (!isValidPositiveInt(issueNumber)) {
        throw std::invalid_argument("Issue number must be a positive number.");
    }
    if (!isValidTitle(month)) {
        throw std::invalid_argument("Month cannot be empty.");
    }
}

void Magazine::display() const {
    std::cout << *this << '\n'
              << "  Details: Issue: " << issueNumber << " | Month: " << month << std::endl;
}

std::string Magazine::getType() const { return "Magazine"; }

void Magazine::saveToFile(std::ofstream& out) const {
    out << "[Magazine]\n";
    out << "ID: " << id << '\n';
    out << "Title: " << title << '\n';
    out << "Publisher: " << creator << '\n';
    out << "Year: " << publicationYear << '\n';
    out << "Issue Number: " << issueNumber << '\n';
    out << "Month: " << month << '\n';
    out << "Status: " << (available ? "Available" : "Borrowed") << '\n';
    out << "Late fee per day: 0.30 GEL\n";
    if (!available) {
        out << "Borrower: " << borrowerName << '\n';
        out << "Borrower ID: " << borrowerId << '\n';
        out << "Borrow Date: " << borrowDate.toString() << '\n';
        out << "Due Date: " << dueDate.toString() << '\n';
    }
    out << '\n';
}

double Magazine::calculateLateFee(int overdueDays) const {
    return overdueDays * 0.30;
}
