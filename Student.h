#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

// student can borrow 3 items for 14 days
class Student : public User {
public:
    Student(int id, const std::string& name, const std::string& email);

    std::string getRole() const override;
    int getMaxLoans() const override;
    int getLoanPeriodDays() const override;
    void saveToFile(std::ostream& out) const override;
};

#endif
