#ifndef DVD_H
#define DVD_H

#include "LibraryItem.h"

#include <fstream>
#include <string>

// dvd - creator is director, fee 1.00 GEL/day
class DVD : public LibraryItem {
private:
    int durationMinutes;
    std::string ageRating;

public:
    DVD(int id, const std::string& title, const std::string& director, int year,
        int durationMinutes, const std::string& ageRating);

    void display() const override;
    std::string getType() const override;
    void saveToFile(std::ofstream& out) const override;
    double calculateLateFee(int overdueDays) const override;
};

#endif
