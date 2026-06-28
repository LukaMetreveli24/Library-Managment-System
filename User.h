#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>

// base class for people who borrow stuff (student or teacher)
class User {
protected:
    int id;
    std::string name;
    std::string email;
    std::vector<int> borrowedItemIds;

public:
    User(int id, const std::string& name, const std::string& email);
    virtual ~User();

    int getId() const;
    std::string getName() const;
    std::string getEmail() const;
    const std::vector<int>& getBorrowedItems() const;

    bool hasBorrowed(int itemId) const;
    void addBorrowedItem(int itemId);
    void removeBorrowedItem(int itemId);
    int getBorrowedCount() const;

    virtual std::string getRole() const = 0;
    virtual int getMaxLoans() const = 0;
    virtual int getLoanPeriodDays() const = 0;
    virtual void display() const;
    virtual void saveToFile(std::ostream& out) const = 0;

    bool operator==(const User& other) const;
};

#endif
