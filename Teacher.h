#ifndef TEACHER_H
#define TEACHER_H

#include "User.h"

// teacher can borrow 10 items for 30 days
class Teacher : public User {
public:
    Teacher(int id, const std::string& name, const std::string& email);

    std::string getRole() const override;
    int getMaxLoans() const override;
    int getLoanPeriodDays() const override;
    void saveToFile(std::ostream& out) const override;
};

#endif
