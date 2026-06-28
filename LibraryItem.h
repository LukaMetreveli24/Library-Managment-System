#ifndef LIBRARY_ITEM_H
#define LIBRARY_ITEM_H

#include "Date.h"

#include <fstream>
#include <iostream>
#include <string>

// abstract class - you cant make a LibraryItem directly, only Book DVD etc
class LibraryItem {
protected:
    int id;
    std::string title;
    std::string creator;       // author or publisher or director
    int publicationYear;
    bool available;

    int borrowerId;
    std::string borrowerName;
    Date borrowDate;
    Date dueDate;

public:
    LibraryItem(int id, const std::string& title, const std::string& creator, int publicationYear);
    virtual ~LibraryItem();

    static int getCurrentYear();
    static bool isValidId(int id);
    static bool isValidTitle(const std::string& value);
    static bool isValidCreator(const std::string& value);
    static bool isValidPublicationYear(int year);
    static bool isValidPositiveInt(int value);

    int getId() const;
    std::string getTitle() const;
    std::string getCreator() const;
    int getPublicationYear() const;
    int getYear() const;
    bool getAvailable() const;
    int getBorrowerId() const;
    std::string getBorrowerName() const;
    Date getBorrowDate() const;
    Date getDueDate() const;

    void setTitle(const std::string& newTitle);
    void setCreator(const std::string& newCreator);
    void setPublicationYear(int year);

    bool isAvailable() const;
    void markBorrowed(int userId, const std::string& name, const Date& borrowedOn, int loanDays);
    void markReturned();
    void restoreBorrowState(bool isAvailable, int userId, const std::string& name,
                            const Date& borrowedOn, const Date& dueOn);

    int daysOverdue(const Date& today) const;

    // pure virtual - every child class must write these
    virtual void display() const = 0;
    virtual std::string getType() const = 0;
    virtual void saveToFile(std::ofstream& out) const = 0;
    virtual double calculateLateFee(int overdueDays) const = 0;

    virtual std::string getSearchField() const;

    // operator overloading for the assignment
    bool operator==(const LibraryItem& other) const;
    bool operator<(const LibraryItem& other) const;
};

// prints item info to a stream (used by cout << item)
std::ostream& operator<<(std::ostream& out, const LibraryItem& item);

#endif
