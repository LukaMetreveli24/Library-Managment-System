// Library.cpp - all the functions for the library (add, search, borrow, save, load, etc.)

#include "Library.h"

#include "LibraryException.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

// helpers for reading [Book] blocks from file - only used in this cpp file
namespace {

struct ItemRecord {
    std::string typeTag;
    std::map<std::string, std::string> fields;
};

std::string toLowerCopy(const std::string& text) {
    std::string lowered = text;
    std::transform(lowered.begin(), lowered.end(), lowered.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return lowered;
}

bool parseKeyValueLine(const std::string& line, std::string& key, std::string& value) {
    const size_t colonPos = line.find(':');
    if (colonPos == std::string::npos) {
        return false;
    }
    key = line.substr(0, colonPos);
    value = line.substr(colonPos + 1);
    return true;
}

std::string trimLocal(const std::string& value) {
    size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }
    size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(start, end - start);
}

const std::string& fieldValue(const ItemRecord& record, const std::string& key) {
    static const std::string empty;
    auto it = record.fields.find(key);
    return it == record.fields.end() ? empty : it->second;
}

bool hasField(const ItemRecord& record, const std::string& key) {
    auto it = record.fields.find(key);
    return it != record.fields.end() && !trimLocal(it->second).empty();
}

std::vector<std::string> splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, delimiter)) {
        parts.push_back(part);
    }
    return parts;
}

Date parseDateValue(const std::string& text) {
    auto parts = splitLine(trimLocal(text), '-');
    if (parts.size() != 3) {
        throw std::invalid_argument("Invalid date format.");
    }
    return Date{std::stoi(parts[0]), std::stoi(parts[1]), std::stoi(parts[2])};
}

void applyBorrowState(LibraryItem* item, const ItemRecord& record) {
    const std::string statusText = fieldValue(record, "Status");
    if (toLowerCopy(trimLocal(statusText)) != "borrowed") {
        return;
    }

    int borrowerId = -1;
    if (hasField(record, "Borrower ID")) {
        borrowerId = std::stoi(trimLocal(fieldValue(record, "Borrower ID")));
    }

    std::string borrowerName = hasField(record, "Borrower") ? trimLocal(fieldValue(record, "Borrower"))
                                                            : "Unknown";
    Date borrowDate = hasField(record, "Borrow Date")
                          ? parseDateValue(fieldValue(record, "Borrow Date"))
                          : Date();
    Date dueDate =
        hasField(record, "Due Date") ? parseDateValue(fieldValue(record, "Due Date")) : Date();

    item->restoreBorrowState(false, borrowerId, borrowerName, borrowDate, dueDate);
}

// reads one [Book] or [DVD] block from file and makes the right object
std::unique_ptr<LibraryItem> createItemFromRecord(const ItemRecord& record) {
    try {
        const std::string type = toLowerCopy(trimLocal(record.typeTag));

        if (type == "book") {
            if (!hasField(record, "ID") || !hasField(record, "Title") || !hasField(record, "Author") ||
                !hasField(record, "Year") || !hasField(record, "Pages") || !hasField(record, "Genre")) {
                return nullptr;
            }

            const int id = std::stoi(trimLocal(fieldValue(record, "ID")));
            const int year = std::stoi(trimLocal(fieldValue(record, "Year")));
            const int pages = std::stoi(trimLocal(fieldValue(record, "Pages")));
            if (!LibraryItem::isValidId(id) || !LibraryItem::isValidPublicationYear(year) ||
                !LibraryItem::isValidPositiveInt(pages)) {
                return nullptr;
            }

            auto item = std::make_unique<Book>(
                id, trimLocal(fieldValue(record, "Title")), trimLocal(fieldValue(record, "Author")),
                year, pages, trimLocal(fieldValue(record, "Genre")));
            applyBorrowState(item.get(), record);
            return item;
        }

        if (type == "magazine") {
            if (!hasField(record, "ID") || !hasField(record, "Title") ||
                !hasField(record, "Publisher") || !hasField(record, "Year") ||
                !hasField(record, "Issue Number") || !hasField(record, "Month")) {
                return nullptr;
            }

            const int id = std::stoi(trimLocal(fieldValue(record, "ID")));
            const int year = std::stoi(trimLocal(fieldValue(record, "Year")));
            const int issue = std::stoi(trimLocal(fieldValue(record, "Issue Number")));
            if (!LibraryItem::isValidId(id) || !LibraryItem::isValidPublicationYear(year) ||
                !LibraryItem::isValidPositiveInt(issue)) {
                return nullptr;
            }

            auto item = std::make_unique<Magazine>(
                id, trimLocal(fieldValue(record, "Title")),
                trimLocal(fieldValue(record, "Publisher")), year, issue,
                trimLocal(fieldValue(record, "Month")));
            applyBorrowState(item.get(), record);
            return item;
        }

        if (type == "dvd") {
            if (!hasField(record, "ID") || !hasField(record, "Title") ||
                !hasField(record, "Director") || !hasField(record, "Year") ||
                !hasField(record, "Duration") || !hasField(record, "Age Rating")) {
                return nullptr;
            }

            const int id = std::stoi(trimLocal(fieldValue(record, "ID")));
            const int year = std::stoi(trimLocal(fieldValue(record, "Year")));
            const int duration = std::stoi(trimLocal(fieldValue(record, "Duration")));
            if (!LibraryItem::isValidId(id) || !LibraryItem::isValidPublicationYear(year) ||
                !LibraryItem::isValidPositiveInt(duration)) {
                return nullptr;
            }

            auto item = std::make_unique<DVD>(
                id, trimLocal(fieldValue(record, "Title")),
                trimLocal(fieldValue(record, "Director")), year, duration,
                trimLocal(fieldValue(record, "Age Rating")));
            applyBorrowState(item.get(), record);
            return item;
        }

        if (type == "research paper" || type == "researchpaper" || type == "paper") {
            if (!hasField(record, "ID") || !hasField(record, "Title") ||
                !hasField(record, "Author") || !hasField(record, "Year") ||
                !hasField(record, "Journal") || !hasField(record, "DOI")) {
                return nullptr;
            }

            const int id = std::stoi(trimLocal(fieldValue(record, "ID")));
            const int year = std::stoi(trimLocal(fieldValue(record, "Year")));
            const std::string doi = trimLocal(fieldValue(record, "DOI"));
            if (!LibraryItem::isValidId(id) || !LibraryItem::isValidPublicationYear(year) ||
                !ResearchPaper::isValidDoi(doi)) {
                return nullptr;
            }

            auto item = std::make_unique<ResearchPaper>(
                id, trimLocal(fieldValue(record, "Title")),
                trimLocal(fieldValue(record, "Author")), year,
                trimLocal(fieldValue(record, "Journal")), doi);
            applyBorrowState(item.get(), record);
            return item;
        }

        return nullptr;
    } catch (const std::exception&) {
        return nullptr;
    }
}

}  // namespace

Library::Library() : nextItemId(1), nextUserId(1) {}

std::string Library::trim(const std::string& value) {
    size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }
    size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(start, end - start);
}

std::vector<std::string> Library::split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;
    while (std::getline(ss, part, delimiter)) {
        parts.push_back(part);
    }
    return parts;
}

Date Library::parseDate(const std::string& text) {
    auto parts = split(text, '-');
    if (parts.size() != 3) {
        throw std::invalid_argument("Date must be YYYY-MM-DD.");
    }
    return Date{std::stoi(parts[0]), std::stoi(parts[1]), std::stoi(parts[2])};
}

// find item by id in the vector, returns nullptr if not found
LibraryItem* Library::findItem(int id) {
    for (const auto& itemPtr : items) {
        if (itemPtr->getId() == id) {
            return itemPtr.get();
        }
    }
    return nullptr;
}

const LibraryItem* Library::findItem(int id) const {
    for (const auto& itemPtr : items) {
        if (itemPtr->getId() == id) {
            return itemPtr.get();
        }
    }
    return nullptr;
}

User* Library::findUser(int id) {
    auto it = users.find(id);
    return it == users.end() ? nullptr : it->second.get();
}

const User* Library::findUser(int id) const {
    auto it = users.find(id);
    return it == users.end() ? nullptr : it->second.get();
}

void Library::restoreItemState(LibraryItem* item, bool isAvailable, int borrowerId,
                               const std::string& borrowerName, const Date& borrowDate,
                               const Date& dueDate) {
    if (isAvailable) {
        item->restoreBorrowState(true, -1, "", Date(), Date());
    } else {
        item->restoreBorrowState(false, borrowerId, borrowerName, borrowDate, dueDate);
    }
}

// add a new item to the vector
void Library::addItem(std::unique_ptr<LibraryItem> item) {
    if (!item) {
        throw std::invalid_argument("Cannot add empty item.");
    }
    int id = item->getId();
    if (itemExists(id)) {
        throw DuplicateIdException("Item ID " + std::to_string(id) + " already exists.");
    }
    if (id >= nextItemId) {
        nextItemId = id + 1;
    }
    items.push_back(std::move(item));
    std::cout << "Item added successfully.\n";
}

// show all items - calls display() on each one (polymorphism)
void Library::displayAll() const {
    if (items.empty()) {
        std::cout << "No library items found.\n";
        return;
    }

    std::cout << "\n=== Library Collection ===\n";
    for (const auto& itemPtr : items) {
        itemPtr->display();
    }
}

std::string Library::toLowerCase(const std::string& text) {
    std::string lowered = text;
    std::transform(lowered.begin(), lowered.end(), lowered.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return lowered;
}

bool Library::containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) {
        return false;
    }
    return toLowerCase(haystack).find(toLowerCase(needle)) != std::string::npos;
}

void Library::displaySearchResults(const std::vector<const LibraryItem*>& matches) const {
    if (matches.empty()) {
        std::cout << "No matching items found.\n";
        return;
    }

    std::cout << "\n=== Search Results (" << matches.size() << ") ===\n";
    for (const LibraryItem* itemPtr : matches) {
        itemPtr->display();
    }
}

void Library::searchById(int id) const {
    std::vector<const LibraryItem*> results;
    for (const auto& itemPtr : items) {
        if (itemPtr->getId() == id) {
            results.push_back(itemPtr.get());
        }
    }
    displaySearchResults(results);
}

void Library::searchByTitle(const std::string& keyword) const {
    std::vector<const LibraryItem*> results;
    for (const auto& itemPtr : items) {
        if (containsIgnoreCase(itemPtr->getTitle(), keyword)) {
            results.push_back(itemPtr.get());
        }
    }
    displaySearchResults(results);
}

void Library::searchByCreator(const std::string& keyword) const {
    std::vector<const LibraryItem*> results;
    for (const auto& itemPtr : items) {
        if (containsIgnoreCase(itemPtr->getCreator(), keyword)) {
            results.push_back(itemPtr.get());
        }
    }
    displaySearchResults(results);
}

void Library::searchByYear(int year) const {
    std::vector<const LibraryItem*> results;
    for (const auto& itemPtr : items) {
        if (itemPtr->getYear() == year) {
            results.push_back(itemPtr.get());
        }
    }
    displaySearchResults(results);
}

void Library::searchByType(const std::string& typeKeyword) const {
    std::vector<const LibraryItem*> results;
    for (const auto& itemPtr : items) {
        if (containsIgnoreCase(itemPtr->getType(), typeKeyword)) {
            results.push_back(itemPtr.get());
        }
    }
    displaySearchResults(results);
}

// borrow an item if its available
void Library::borrowItem(int itemId, int userId, const Date& borrowDate) {
    LibraryItem* item = findItem(itemId);
    if (!item) {
        throw ItemNotFoundException("Item ID " + std::to_string(itemId) + " not found.");
    }

    if (!item->isAvailable()) {
        throw BorrowException("Item is already borrowed and not available.");
    }

    User* user = findUser(userId);
    if (!user) {
        throw UserNotFoundException("User ID " + std::to_string(userId) + " not found.");
    }

    if (user->getBorrowedCount() >= user->getMaxLoans()) {
        throw BorrowException("Loan limit reached for this " + user->getRole() + ".");
    }

    item->markBorrowed(userId, user->getName(), borrowDate, user->getLoanPeriodDays());
    user->addBorrowedItem(itemId);

    std::cout << "Item borrowed successfully.\n"
              << "Borrower: " << item->getBorrowerName() << '\n'
              << "Borrow date: " << item->getBorrowDate() << '\n'
              << "Due date: " << item->getDueDate() << '\n';
}

void Library::addToWaitingList(int itemId, int userId) {
    LibraryItem* item = findItem(itemId);
    if (!item) {
        throw ItemNotFoundException("Item ID " + std::to_string(itemId) + " not found.");
    }
    if (!findUser(userId)) {
        throw UserNotFoundException("User ID " + std::to_string(userId) + " not found.");
    }
    if (item->isAvailable()) {
        throw BorrowException("Item is available. Borrow it directly instead of joining a waiting list.");
    }

    waitingLists[itemId].push(userId);
    std::cout << "Added to waiting list for item " << itemId << " (position "
              << waitingLists[itemId].size() << ").\n";
}

// return item and calculate late fee using the right type (book, dvd, etc)
void Library::returnItem(int itemId, int overdueDays) {
    if (overdueDays < 0) {
        throw std::invalid_argument("Overdue days cannot be negative.");
    }

    LibraryItem* item = findItem(itemId);
    if (!item) {
        throw ItemNotFoundException("Item ID " + std::to_string(itemId) + " not found.");
    }

    if (item->isAvailable()) {
        throw BorrowException("Item is not currently borrowed.");
    }

    int borrowerId = item->getBorrowerId();
    User* user = findUser(borrowerId);
    if (user) {
        user->removeBorrowedItem(itemId);
    }

    double fee = item->calculateLateFee(overdueDays);

    item->markReturned();

    std::cout << "Item marked as available.\n";
    if (overdueDays > 0) {
        std::cout << "Overdue days: " << overdueDays << '\n'
                  << "Late fee (" << item->getType() << " rate): " << std::fixed
                  << std::setprecision(2) << fee << " GEL\n";
    } else {
        std::cout << "Returned on time. Late fee: 0.00 GEL\n";
    }

    auto waitIt = waitingLists.find(itemId);
    if (waitIt != waitingLists.end() && !waitIt->second.empty()) {
        int nextUserId = waitIt->second.front();
        waitIt->second.pop();

        try {
            borrowItem(itemId, nextUserId, Date{2026, 1, 1});
            std::cout << "Item automatically assigned to next user on waiting list (ID "
                      << nextUserId << ").\n";
        } catch (const LibraryException& ex) {
            std::cout << "Waiting user could not borrow automatically: " << ex.what() << '\n';
        }

        if (waitIt->second.empty()) {
            waitingLists.erase(waitIt);
        }
    }
}

bool Library::isEmpty() const {
    return items.empty();
}

void Library::displayAllNumbered() const {
    if (items.empty()) {
        std::cout << "No library items found.\n";
        return;
    }

    std::cout << "\n=== Library Collection (numbered) ===\n";
    int index = 1;
    for (const auto& itemPtr : items) {
        std::cout << "[" << index << "] ";
        itemPtr->display();
        ++index;
    }
}

void Library::deleteItemById(int itemId) {
    if (items.empty()) {
        std::cout << "Collection is empty. No items to delete.\n";
        return;
    }

    auto it = std::find_if(items.begin(), items.end(), [itemId](const std::unique_ptr<LibraryItem>& ptr) {
        return ptr->getId() == itemId;
    });
    if (it == items.end()) {
        throw ItemNotFoundException("Item ID " + std::to_string(itemId) + " not found.");
    }

    if (!(*it)->isAvailable()) {
        throw BorrowException("Cannot delete a borrowed item. Return it first.");
    }

    for (auto& userPair : users) {
        userPair.second->removeBorrowedItem(itemId);
    }
    waitingLists.erase(itemId);
    items.erase(it);
    std::cout << "Item deleted successfully (ID " << itemId << ").\n";
}

void Library::deleteItemByDisplayIndex(int displayIndex) {
    if (items.empty()) {
        std::cout << "Collection is empty. No items to delete.\n";
        return;
    }

    if (displayIndex < 1 || displayIndex > static_cast<int>(items.size())) {
        throw ItemNotFoundException(
            "Invalid index. Enter a number between 1 and " + std::to_string(items.size()) + ".");
    }

    int itemId = items[static_cast<size_t>(displayIndex - 1)]->getId();
    deleteItemById(itemId);
}

// sort items then print them
void Library::sortAndDisplay(ItemSortField field) const {
    if (items.empty()) {
        std::cout << "No library items to sort.\n";
        return;
    }

    std::vector<LibraryItem*> sortedItems;
    sortedItems.reserve(items.size());
    for (const auto& itemPtr : items) {
        sortedItems.push_back(itemPtr.get());
    }

    std::string sortLabel;
    switch (field) {
        case ItemSortField::Title:
            sortLabel = "Title";
            std::sort(sortedItems.begin(), sortedItems.end(),
                      [](const LibraryItem* a, const LibraryItem* b) {
                          return a->getTitle() < b->getTitle();
                      });
            break;
        case ItemSortField::Year:
            sortLabel = "Publication Year";
            std::sort(sortedItems.begin(), sortedItems.end(),
                      [](const LibraryItem* a, const LibraryItem* b) { return *a < *b; });
            break;
        case ItemSortField::Type:
            sortLabel = "Item Type";
            std::sort(sortedItems.begin(), sortedItems.end(),
                      [](const LibraryItem* a, const LibraryItem* b) {
                          if (a->getType() != b->getType()) {
                              return a->getType() < b->getType();
                          }
                          return a->getId() < b->getId();
                      });
            break;
        case ItemSortField::Availability:
            sortLabel = "Availability Status";
            std::sort(sortedItems.begin(), sortedItems.end(),
                      [](const LibraryItem* a, const LibraryItem* b) {
                          if (a->isAvailable() != b->isAvailable()) {
                              return a->isAvailable() > b->isAvailable();
                          }
                          return a->getId() < b->getId();
                      });
            break;
    }

    std::cout << "\n=== Items Sorted by " << sortLabel << " ===\n";
    for (const LibraryItem* itemPtr : sortedItems) {
        itemPtr->display();
    }
}

// print report with counts and oldest/newest item
void Library::writeReport(std::ostream& out) const {
    int total = static_cast<int>(items.size());
    int available = 0;
    int borrowed = 0;
    int bookCount = 0;
    int magazineCount = 0;
    int dvdCount = 0;
    int paperCount = 0;

    const LibraryItem* oldest = nullptr;
    const LibraryItem* newest = nullptr;

    for (const auto& itemPtr : items) {
        const LibraryItem* item = itemPtr.get();

        if (item->isAvailable()) {
            ++available;
        } else {
            ++borrowed;
        }

        const std::string type = item->getType();
        if (type == "Book") {
            ++bookCount;
        } else if (type == "Magazine") {
            ++magazineCount;
        } else if (type == "DVD") {
            ++dvdCount;
        } else if (type == "Research Paper") {
            ++paperCount;
        }

        if (!oldest || item->getYear() < oldest->getYear() ||
            (item->getYear() == oldest->getYear() && item->getId() < oldest->getId())) {
            oldest = item;
        }
        if (!newest || item->getYear() > newest->getYear() ||
            (item->getYear() == newest->getYear() && item->getId() > newest->getId())) {
            newest = item;
        }
    }

    out << "\n========== Library Report ==========\n\n";

    out << "--- Item Counts ---\n";
    out << "Total items: " << total << '\n';
    out << "Available items: " << available << '\n';
    out << "Borrowed items: " << borrowed << "\n\n";

    out << "--- Items by Type ---\n";
    out << "Books: " << bookCount << '\n';
    out << "Magazines: " << magazineCount << '\n';
    out << "DVDs: " << dvdCount << '\n';
    out << "Research Papers: " << paperCount << "\n\n";

    out << "--- Publication Year Range ---\n";
    if (oldest) {
        out << "Oldest item: " << *oldest << " (Year: " << oldest->getYear() << ")\n";
    } else {
        out << "Oldest item: N/A (collection is empty)\n";
    }

    if (newest) {
        out << "Newest item: " << *newest << " (Year: " << newest->getYear() << ")\n";
    } else {
        out << "Newest item: N/A (collection is empty)\n";
    }

    out << "====================================\n";
}

void Library::generateReport() const {
    writeReport(std::cout);
}

void Library::exportReport(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        throw FileIOException("Could not create report file: " + filename);
    }

    writeReport(out);

    if (!items.empty()) {
        out << "\n--- Full Item List ---\n";
        for (const auto& itemPtr : items) {
            out << *itemPtr << '\n';
        }
    }

    std::cout << "Report exported to " << filename << '\n';
}

// Menu 9: Save all items via polymorphic saveToFile() + users + waiting lists.
void Library::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        throw FileIOException("Could not open file for writing: " + filename);
    }

    out << "# Library data file\n";
    out << "# Item records use [Book], [Magazine], [DVD], [Research Paper] blocks\n";
    out << "NEXT_ITEM_ID|" << nextItemId << '\n';
    out << "NEXT_USER_ID|" << nextUserId << '\n';
    out << "ITEM_COUNT|" << items.size() << '\n';

    for (const auto& itemPtr : items) {
        itemPtr->saveToFile(out);
    }

    for (const auto& pair : users) {
        pair.second->saveToFile(out);
    }

    for (const auto& pair : waitingLists) {
        out << "WAIT|" << pair.first << '|';
        std::queue<int> copy = pair.second;
        bool first = true;
        while (!copy.empty()) {
            if (!first) {
                out << ',';
            }
            out << copy.front();
            copy.pop();
            first = false;
        }
        out << '\n';
    }

    if (!out.good()) {
        throw FileIOException("Error while writing to file: " + filename);
    }

    std::cout << "Saved " << items.size() << " item(s) to " << filename << ".\n";
    std::cout << "Format: block records such as [Book], [Magazine], [DVD], [Research Paper].\n";
}

// old pipe format BOOK|id|title|... still works when loading
bool Library::loadLegacyItemLine(const std::string& line, int& loadedCount, int& skippedCount) {
    auto parts = split(line, '|');
    if (parts.size() < 11) {
        return false;
    }

    if (parts[0] != "BOOK" && parts[0] != "MAGAZINE" && parts[0] != "DVD" && parts[0] != "PAPER") {
        return false;
    }

    try {
        int id = std::stoi(parts[1]);
        char statusChar = parts[7][0];
        int borrowerId = std::stoi(parts[8]);
        std::string borrowerName;
        Date borrowDate;
        Date dueDate;
        if (parts.size() >= 12) {
            borrowerName = parts[9];
            borrowDate = parseDate(parts[10]);
            dueDate = parseDate(parts[11]);
        } else {
            borrowDate = parseDate(parts[9]);
            dueDate = parseDate(parts[10]);
        }

        std::unique_ptr<LibraryItem> item;
        if (parts[0] == "BOOK") {
            item = std::make_unique<Book>(id, parts[2], parts[3], std::stoi(parts[4]),
                                          std::stoi(parts[5]), parts[6]);
        } else if (parts[0] == "MAGAZINE") {
            item = std::make_unique<Magazine>(id, parts[2], parts[3], std::stoi(parts[4]),
                                              std::stoi(parts[5]), parts[6]);
        } else if (parts[0] == "DVD") {
            item = std::make_unique<DVD>(id, parts[2], parts[3], std::stoi(parts[4]),
                                         std::stoi(parts[5]), parts[6]);
        } else {
            item = std::make_unique<ResearchPaper>(id, parts[2], parts[3], std::stoi(parts[4]),
                                                   parts[5], parts[6]);
        }

        restoreItemState(item.get(), statusChar == 'A', borrowerId, borrowerName, borrowDate,
                         dueDate);
        items.push_back(std::move(item));
        ++loadedCount;
        return true;
    } catch (const std::exception&) {
        ++skippedCount;
        std::cout << "Skipped invalid legacy record: " << line << '\n';
        return true;
    }
}

// load items from file, skip bad lines
void Library::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw FileIOException("Could not open file for reading: " + filename);
    }

    items.clear();
    users.clear();
    waitingLists.clear();

    std::vector<ItemRecord> blockRecords;
    std::vector<std::string> legacyLines;
    ItemRecord currentBlock;
    bool inBlock = false;

    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line.front() == '[' && line.back() == ']') {
            if (inBlock) {
                blockRecords.push_back(currentBlock);
            }
            currentBlock = ItemRecord{};
            currentBlock.typeTag = line.substr(1, line.size() - 2);
            inBlock = true;
            continue;
        }

        if (inBlock) {
            std::string key;
            std::string value;
            if (parseKeyValueLine(line, key, value)) {
                currentBlock.fields[trimLocal(key)] = trimLocal(value);
            }
            continue;
        }

        legacyLines.push_back(line);
    }

    if (inBlock) {
        blockRecords.push_back(currentBlock);
    }

    int loadedCount = 0;
    int skippedCount = 0;

    for (const ItemRecord& record : blockRecords) {
        std::unique_ptr<LibraryItem> item = createItemFromRecord(record);
        if (!item) {
            ++skippedCount;
            std::cout << "Skipped invalid record for type [" << record.typeTag << "].\n";
            continue;
        }

        int itemId = item->getId();
        if (itemExists(itemId)) {
            ++skippedCount;
            std::cout << "Skipped duplicate ID " << itemId << " in file.\n";
            continue;
        }

        items.push_back(std::move(item));
        ++loadedCount;
    }

    for (const std::string& legacyLine : legacyLines) {
        auto parts = split(legacyLine, '|');
        if (parts.empty()) {
            continue;
        }

        if (parts[0] == "NEXT_ITEM_ID" && parts.size() >= 2) {
            nextItemId = std::stoi(parts[1]);
            continue;
        }
        if (parts[0] == "NEXT_USER_ID" && parts.size() >= 2) {
            nextUserId = std::stoi(parts[1]);
            continue;
        }
        if (parts[0] == "ITEM_COUNT") {
            continue;
        }

        if (parts[0] == "WAIT" && parts.size() >= 2) {
            int itemId = std::stoi(parts[1]);
            if (parts.size() >= 3 && !parts[2].empty()) {
                auto userIds = split(parts[2], ',');
                for (const std::string& uid : userIds) {
                    waitingLists[itemId].push(std::stoi(uid));
                }
            }
            continue;
        }

        if (parts[0] == "STUDENT" && parts.size() >= 4) {
            auto student = std::make_unique<Student>(std::stoi(parts[1]), parts[2], parts[3]);
            if (parts.size() >= 5 && !parts[4].empty()) {
                auto borrowed = split(parts[4], ',');
                for (const std::string& idText : borrowed) {
                    student->addBorrowedItem(std::stoi(idText));
                }
            }
            users[student->getId()] = std::move(student);
            continue;
        }

        if (parts[0] == "TEACHER" && parts.size() >= 4) {
            auto teacher = std::make_unique<Teacher>(std::stoi(parts[1]), parts[2], parts[3]);
            if (parts.size() >= 5 && !parts[4].empty()) {
                auto borrowed = split(parts[4], ',');
                for (const std::string& idText : borrowed) {
                    teacher->addBorrowedItem(std::stoi(idText));
                }
            }
            users[teacher->getId()] = std::move(teacher);
            continue;
        }

        loadLegacyItemLine(legacyLine, loadedCount, skippedCount);
    }

    for (const auto& itemPtr : items) {
        if (itemPtr->getId() >= nextItemId) {
            nextItemId = itemPtr->getId() + 1;
        }
    }

    std::cout << "\n--- Load Summary ---\n";
    std::cout << "Records loaded successfully: " << loadedCount << '\n';
    std::cout << "Records skipped: " << skippedCount << '\n';
    std::cout << "Total items now in library: " << items.size() << '\n';
}

void Library::addStudent(const std::string& name, const std::string& email) {
    auto student = std::make_unique<Student>(nextUserId, name, email);
    users[nextUserId] = std::move(student);
    std::cout << "Student account created with ID " << nextUserId << ".\n";
    ++nextUserId;
}

void Library::addTeacher(const std::string& name, const std::string& email) {
    auto teacher = std::make_unique<Teacher>(nextUserId, name, email);
    users[nextUserId] = std::move(teacher);
    std::cout << "Teacher account created with ID " << nextUserId << ".\n";
    ++nextUserId;
}

void Library::displayUsers() const {
    if (users.empty()) {
        std::cout << "No registered users.\n";
        return;
    }
    std::cout << "\n=== Registered Users ===\n";
    for (const auto& pair : users) {
        pair.second->display();
    }
}

void Library::displayWaitingList(int itemId) const {
    auto it = waitingLists.find(itemId);
    if (it == waitingLists.end() || it->second.empty()) {
        std::cout << "No waiting list for item " << itemId << ".\n";
        return;
    }
    std::cout << "Waiting list for item " << itemId << ": ";
    std::queue<int> copy = it->second;
    while (!copy.empty()) {
        std::cout << copy.front() << ' ';
        copy.pop();
    }
    std::cout << '\n';
}

int Library::getNextItemId() const { return nextItemId; }
bool Library::itemExists(int id) const { return findItem(id) != nullptr; }
bool Library::userExists(int id) const { return users.count(id) > 0; }
