// ResearchPaper.cpp - research paper item, 0.20 GEL late fee per day

#include "ResearchPaper.h"

bool ResearchPaper::isValidDoi(const std::string& value) {
    return !value.empty();
}

ResearchPaper::ResearchPaper(int id, const std::string& title, const std::string& author,
                             int year, const std::string& journal, const std::string& doi)
    : LibraryItem(id, title, author, year), journal(journal), doi(doi) {
    if (!isValidTitle(journal)) {
        throw std::invalid_argument("Journal cannot be empty.");
    }
    if (!isValidDoi(doi)) {
        throw std::invalid_argument("DOI cannot be empty for research papers.");
    }
}

void ResearchPaper::display() const {
    std::cout << *this << '\n'
              << "  Details: Journal: " << journal << " | DOI: " << doi << std::endl;
}

std::string ResearchPaper::getType() const { return "Research Paper"; }

void ResearchPaper::saveToFile(std::ofstream& out) const {
    out << "[Research Paper]\n";
    out << "ID: " << id << '\n';
    out << "Title: " << title << '\n';
    out << "Author: " << creator << '\n';
    out << "Year: " << publicationYear << '\n';
    out << "Journal: " << journal << '\n';
    out << "DOI: " << doi << '\n';
    out << "Status: " << (available ? "Available" : "Borrowed") << '\n';
    out << "Late fee per day: 0.20 GEL\n";
    if (!available) {
        out << "Borrower: " << borrowerName << '\n';
        out << "Borrower ID: " << borrowerId << '\n';
        out << "Borrow Date: " << borrowDate.toString() << '\n';
        out << "Due Date: " << dueDate.toString() << '\n';
    }
    out << '\n';
}

double ResearchPaper::calculateLateFee(int overdueDays) const {
    return overdueDays * 0.20;
}
