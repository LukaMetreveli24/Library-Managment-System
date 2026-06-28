// Date.cpp - functions for the Date class

#include "Date.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

// default date
Date::Date() : year(2000), month(1), day(1) {}

// make a date and check its valid
Date::Date(int year, int month, int day) {
    if (!isValid(year, month, day)) {
        throw std::invalid_argument("Invalid date.");
    }
    this->year = year;
    this->month = month;
    this->day = day;
}

bool Date::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(int y, int m) {
    static const int daysPerMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) {
        return 0;
    }
    if (m == 2 && isLeapYear(y)) {
        return 29;
    }
    return daysPerMonth[m];
}

bool Date::isValid(int y, int m, int d) {
    if (y < 1 || m < 1 || m > 12 || d < 1) {
        return false;
    }
    return d <= daysInMonth(y, m);
}

int Date::getYear() const { return year; }
int Date::getMonth() const { return month; }
int Date::getDay() const { return day; }

// format like 2026-05-19
std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << '-'
        << std::setw(2) << month << '-'
        << std::setw(2) << day;
    return oss.str();
}

// how many days between this date and another date
int Date::daysSince(const Date& other) const {
    auto toDays = [](const Date& d) {
        int y = d.year;
        int m = d.month;
        int day = d.day;
        int total = day;
        for (int i = 1; i < m; ++i) {
            total += daysInMonth(y, i);
        }
        for (int i = 0; i < y; ++i) {
            total += isLeapYear(i) ? 366 : 365;
        }
        return total;
    };
    return toDays(*this) - toDays(other);
}

// add days to this date and return new date
Date Date::addDays(int days) const {
    int y = year;
    int m = month;
    int d = day + days;

    while (d > daysInMonth(y, m)) {
        d -= daysInMonth(y, m);
        ++m;
        if (m > 12) {
            m = 1;
            ++y;
        }
    }
    while (d < 1) {
        --m;
        if (m < 1) {
            m = 12;
            --y;
        }
        d += daysInMonth(y, m);
    }
    return Date{y, m, d};
}

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.toString();
    return os;
}
