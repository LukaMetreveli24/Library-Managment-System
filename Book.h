#ifndef BOOK_H
#define BOOK_H

#include "LibraryItem.h"

#include <fstream>
#include <string>

// book item - late fee is 0.50 GEL per day
class Book : public LibraryItem {
private:
    int pages;
    std::string genre;

public:
    Book(int id, const std::string& title, const std::string& author, int year, int pages,
         const std::string& genre);

    int getPages() const;
    std::string getGenre() const;
    void setPages(int pages);
    void setGenre(const std::string& genre);

    void display() const override;
    std::string getType() const override;
    void saveToFile(std::ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;
};

#endif
