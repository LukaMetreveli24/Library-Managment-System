// Student.cpp - student can borrow 3 items for 14 days

#include "Student.h"

Student::Student(int id, const std::string& name, const std::string& email)
    : User(id, name, email) {}

std::string Student::getRole() const { return "Student"; }

int Student::getMaxLoans() const { return 3; }

int Student::getLoanPeriodDays() const { return 14; }

void Student::saveToFile(std::ostream& out) const {
    out << "STUDENT|" << id << '|' << name << '|' << email << '|';
    for (size_t i = 0; i < borrowedItemIds.size(); ++i) {
        out << borrowedItemIds[i];
        if (i + 1 < borrowedItemIds.size()) {
            out << ',';
        }
    }
    out << '\n';
}
