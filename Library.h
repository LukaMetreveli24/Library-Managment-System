#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "DVD.h"
#include "Date.h"
#include "Magazine.h"
#include "ResearchPaper.h"
#include "Student.h"
#include "Teacher.h"
#include "User.h"

#include <map>
#include <memory>
#include <queue>
#include <string>
#include <vector>

enum class ItemSortField { Title, Year, Type, Availability };

// main class that holds all items and does menu stuff
class Library {
private:
    std::vector<std::unique_ptr<LibraryItem>> items;
    std::map<int, std::unique_ptr<User>> users;
    std::map<int, std::queue<int>> waitingLists;
    int nextItemId;
    int nextUserId;

    static std::string trim(const std::string& value);
    static std::vector<std::string> split(const std::string& line, char delimiter);
    static Date parseDate(const std::string& text);

    LibraryItem* findItem(int id);
    const LibraryItem* findItem(int id) const;
    User* findUser(int id);
    const User* findUser(int id) const;

    void restoreItemState(LibraryItem* item, bool isAvailable, int borrowerId,
                          const std::string& borrowerName, const Date& borrowDate,
                          const Date& dueDate);
    void writeReport(std::ostream& out) const;
    bool loadLegacyItemLine(const std::string& line, int& loadedCount, int& skippedCount);

    static std::string toLowerCase(const std::string& text);
    static bool containsIgnoreCase(const std::string& haystack, const std::string& needle);
    void displaySearchResults(const std::vector<const LibraryItem*>& matches) const;

public:
    Library();

    void addItem(std::unique_ptr<LibraryItem> item);
    void displayAll() const;
    void searchById(int id) const;
    void searchByTitle(const std::string& keyword) const;
    void searchByCreator(const std::string& keyword) const;
    void searchByYear(int year) const;
    void searchByType(const std::string& typeKeyword) const;
    void borrowItem(int itemId, int userId, const Date& borrowDate);
    void addToWaitingList(int itemId, int userId);
    void returnItem(int itemId, int overdueDays);
    void deleteItemById(int itemId);
    void deleteItemByDisplayIndex(int displayIndex);
    void displayAllNumbered() const;
    bool isEmpty() const;
    void sortAndDisplay(ItemSortField field) const;
    void generateReport() const;
    void exportReport(const std::string& filename) const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);

    void addStudent(const std::string& name, const std::string& email);
    void addTeacher(const std::string& name, const std::string& email);
    void displayUsers() const;
    void displayWaitingList(int itemId) const;

    int getNextItemId() const;
    bool itemExists(int id) const;
    bool userExists(int id) const;
};

#endif
