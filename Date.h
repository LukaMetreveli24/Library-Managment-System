#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>

// stores a year, month and day - used for borrow dates and due dates
class Date {
public:
    Date();
    Date(int year, int month, int day);

    static bool isValid(int year, int month, int day);

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    std::string toString() const;     // makes a string like 2026-05-19
    int daysSince(const Date& other) const;
    Date addDays(int days) const;

private:
    int year;
    int month;
    int day;

    static bool isLeapYear(int y);
    static int daysInMonth(int y, int m);
};

// so we can print a date with cout
std::ostream& operator<<(std::ostream& os, const Date& date);

#endif
