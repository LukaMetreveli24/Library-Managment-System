// User.cpp - base user class (tracks who borrowed what)

#include "User.h"

#include <algorithm>

User::User(int id, const std::string& name, const std::string& email)
    : id(id), name(name), email(email) {}

User::~User() = default;

int User::getId() const { return id; }
std::string User::getName() const { return name; }
std::string User::getEmail() const { return email; }
const std::vector<int>& User::getBorrowedItems() const { return borrowedItemIds; }

bool User::hasBorrowed(int itemId) const {
    return std::find(borrowedItemIds.begin(), borrowedItemIds.end(), itemId) !=
           borrowedItemIds.end();
}

void User::addBorrowedItem(int itemId) {
    if (!hasBorrowed(itemId)) {
        borrowedItemIds.push_back(itemId);
    }
}

void User::removeBorrowedItem(int itemId) {
    borrowedItemIds.erase(
        std::remove(borrowedItemIds.begin(), borrowedItemIds.end(), itemId),
        borrowedItemIds.end());
}

int User::getBorrowedCount() const {
    return static_cast<int>(borrowedItemIds.size());
}

void User::display() const {
    std::cout << "User ID: " << id << " | Name: " << name << " | Email: " << email
              << " | Role: " << getRole() << " | Borrowed items: " << borrowedItemIds.size()
              << '/' << getMaxLoans() << std::endl;
}

bool User::operator==(const User& other) const {
    return getId() == other.getId();
}
