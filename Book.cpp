// Book.cpp - book type item, 0.50 GEL late fee per day

#include "Book.h"

Book::Book(int id, const std::string& title, const std::string& author, int year, int pages,
           const std::string& genre)
    : LibraryItem(id, title, author, year), pages(pages), genre(genre) {
    if (!isValidPositiveInt(pages)) {
        throw std::invalid_argument("Pages must be a positive number.");
    }
    if (!isValidTitle(genre)) {
        throw std::invalid_argument("Genre cannot be empty.");
    }
}

int Book::getPages() const { return pages; }
std::string Book::getGenre() const { return genre; }

void Book::setPages(int newPages) {
    if (!isValidPositiveInt(newPages)) {
        throw std::invalid_argument("Pages must be a positive number.");
    }
    pages = newPages;
}

void Book::setGenre(const std::string& newGenre) {
    if (newGenre.empty()) {
        throw std::invalid_argument("Genre cannot be empty.");
    }
    genre = newGenre;
}

// show book on screen
void Book::display() const {
    std::cout << *this << '\n'
              << "  Details: Pages: " << pages << " | Genre: " << genre << std::endl;
}

std::string Book::getType() const { return "Book"; }

// write book to file in [Book] format
void Book::saveToFile(std::ofstream& out) const {
    out << "[Book]\n";
    out << "ID: " << id << '\n';
    out << "Title: " << title << '\n';
    out << "Author: " << creator << '\n';
    out << "Year: " << publicationYear << '\n';
    out << "Pages: " << pages << '\n';
    out << "Genre: " << genre << '\n';
    out << "Status: " << (available ? "Available" : "Borrowed") << '\n';
    out << "Late fee per day: 0.50 GEL\n";
    if (!available) {
        out << "Borrower: " << borrowerName << '\n';
        out << "Borrower ID: " << borrowerId << '\n';
        out << "Borrow Date: " << borrowDate.toString() << '\n';
        out << "Due Date: " << dueDate.toString() << '\n';
    }
    out << '\n';
}

double Book::calculateLateFee(int overdueDays) const {
    return overdueDays * 0.50;
}
