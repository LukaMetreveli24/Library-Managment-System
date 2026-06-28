// LibraryItem.cpp - base class for all items (book, dvd, etc)

#include "LibraryItem.h"

// constructor checks id title creator and year
LibraryItem::LibraryItem(int id, const std::string& title, const std::string& creator,
                         int publicationYear)
    : id(id),
      title(title),
      creator(creator),
      publicationYear(publicationYear),
      available(true),
      borrowerId(-1),
      borrowerName(),
      borrowDate(),
      dueDate() {
    if (!isValidId(id)) {
        throw std::invalid_argument("ID must be a positive number.");
    }
    if (!isValidTitle(title)) {
        throw std::invalid_argument("Title cannot be empty.");
    }
    if (!isValidCreator(creator)) {
        throw std::invalid_argument("Creator cannot be empty.");
    }
    if (!isValidPublicationYear(publicationYear)) {
        throw std::invalid_argument(
            "Publication year must be between 1450 and the current year.");
    }
}

LibraryItem::~LibraryItem() = default;

int LibraryItem::getCurrentYear() {
    return 2026;  // fixed year for publication-year validation
}

bool LibraryItem::isValidId(int id) {
    return id > 0;
}

bool LibraryItem::isValidTitle(const std::string& value) {
    return !value.empty();
}

bool LibraryItem::isValidCreator(const std::string& value) {
    return !value.empty();
}

bool LibraryItem::isValidPublicationYear(int year) {
    return year >= 1450 && year <= getCurrentYear();
}

bool LibraryItem::isValidPositiveInt(int value) {
    return value > 0;
}

void LibraryItem::setTitle(const std::string& newTitle) {
    if (!isValidTitle(newTitle)) {
        throw std::invalid_argument("Title cannot be empty.");
    }
    title = newTitle;
}

void LibraryItem::setCreator(const std::string& newCreator) {
    if (!isValidCreator(newCreator)) {
        throw std::invalid_argument("Creator cannot be empty.");
    }
    creator = newCreator;
}

void LibraryItem::setPublicationYear(int year) {
    if (!isValidPublicationYear(year)) {
        throw std::invalid_argument(
            "Publication year must be between 1450 and the current year.");
    }
    publicationYear = year;
}

int LibraryItem::getId() const { return id; }
std::string LibraryItem::getTitle() const { return title; }
std::string LibraryItem::getCreator() const { return creator; }
int LibraryItem::getPublicationYear() const { return publicationYear; }
int LibraryItem::getYear() const { return publicationYear; }
bool LibraryItem::getAvailable() const { return available; }
int LibraryItem::getBorrowerId() const { return borrowerId; }
std::string LibraryItem::getBorrowerName() const { return borrowerName; }
Date LibraryItem::getBorrowDate() const { return borrowDate; }
Date LibraryItem::getDueDate() const { return dueDate; }

bool LibraryItem::isAvailable() const { return available; }

// when someone borrows this item
void LibraryItem::markBorrowed(int userId, const std::string& name, const Date& borrowedOn,
                               int loanDays) {
    available = false;
    borrowerId = userId;
    borrowerName = name;
    borrowDate = borrowedOn;
    dueDate = borrowedOn.addDays(loanDays);
}

// when item is brought back
void LibraryItem::markReturned() {
    available = true;
    borrowerId = -1;
    borrowerName.clear();
}

// used when loading from file
void LibraryItem::restoreBorrowState(bool isAvailable, int userId, const std::string& name,
                                     const Date& borrowedOn, const Date& dueOn) {
    available = isAvailable;
    borrowerId = userId;
    borrowerName = name;
    borrowDate = borrowedOn;
    dueDate = dueOn;
}

int LibraryItem::daysOverdue(const Date& today) const {
    if (available) {
        return 0;
    }
    int overdue = today.daysSince(dueDate);
    return overdue > 0 ? overdue : 0;
}

std::string LibraryItem::getSearchField() const {
    return creator;
}

bool LibraryItem::operator==(const LibraryItem& other) const {
    return id == other.id;
}

bool LibraryItem::operator<(const LibraryItem& other) const {
    if (publicationYear != other.publicationYear) {
        return publicationYear < other.publicationYear;
    }
    return id < other.id;
}

// print one line summary - uses getters only
std::ostream& operator<<(std::ostream& out, const LibraryItem& item) {
    out << "Type: " << item.getType()
        << " | ID: " << item.getId()
        << " | Title: " << item.getTitle()
        << " | Creator: " << item.getCreator()
        << " | Year: " << item.getPublicationYear()
        << " | Status: " << (item.getAvailable() ? "Available" : "Borrowed");
    if (!item.getAvailable()) {
        out << " | Borrower: " << item.getBorrowerName()
            << " | Borrow date: " << item.getBorrowDate()
            << " | Due: " << item.getDueDate();
    }
    return out;
}
