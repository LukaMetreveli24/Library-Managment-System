// Teacher.cpp - teacher can borrow 10 items for 30 days

#include "Teacher.h"

Teacher::Teacher(int id, const std::string& name, const std::string& email)
    : User(id, name, email) {}

std::string Teacher::getRole() const { return "Teacher"; }

int Teacher::getMaxLoans() const { return 10; }

int Teacher::getLoanPeriodDays() const { return 30; }

void Teacher::saveToFile(std::ostream& out) const {
    out << "TEACHER|" << id << '|' << name << '|' << email << '|';
    for (size_t i = 0; i < borrowedItemIds.size(); ++i) {
        out << borrowedItemIds[i];
        if (i + 1 < borrowedItemIds.size()) {
            out << ',';
        }
    }
    out << '\n';
}
