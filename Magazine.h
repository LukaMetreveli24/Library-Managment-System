#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "LibraryItem.h"

#include <fstream>
#include <string>

// magazine - creator is the publisher, fee 0.30 GEL/day
class Magazine : public LibraryItem {
private:
    int issueNumber;
    std::string month;

public:
    Magazine(int id, const std::string& title, const std::string& publisher, int year,
             int issueNumber, const std::string& month);

    void display() const override;
    std::string getType() const override;
    void saveToFile(std::ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;
};

#endif
