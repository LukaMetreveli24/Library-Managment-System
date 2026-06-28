// main.cpp - menu and reading input from user

#include "Book.h"
#include "DVD.h"
#include "Library.h"
#include "LibraryException.h"
#include "LibraryItem.h"
#include "Magazine.h"
#include "ResearchPaper.h"

#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

// fix cin if user types letters instead of numbers
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// keep asking until user types a valid integer
int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInput();
            return value;
        }
        std::cout << "Invalid input. Enter a whole number.\n";
        clearInput();
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

std::string trim(const std::string& value) {
    size_t start = 0;
    while (start < value.size() &&
           std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }
    size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(start, end - start);
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::string value = trim(readLine(prompt));
        if (!value.empty()) {
            return value;
        }
        std::cout << "Value cannot be empty. Please try again.\n";
    }
}

int readPositiveInt(const std::string& prompt) {
    while (true) {
        int value = readInt(prompt);
        if (value > 0) {
            return value;
        }
        std::cout << "Enter a positive number.\n";
    }
}

int readNonNegativeInt(const std::string& prompt) {
    while (true) {
        int value = readInt(prompt);
        if (value >= 0) {
            return value;
        }
        std::cout << "Enter zero or a positive number.\n";
    }
}

int readPublicationYear() {
    while (true) {
        int year = readInt("Publication year: ");
        if (LibraryItem::isValidPublicationYear(year)) {
            return year;
        }
        std::cout << "Publication year must be between 1450 and " << LibraryItem::getCurrentYear()
                  << ".\n";
    }
}

void printMenu() {
    std::cout << "\n===== Library Management System =====\n"
              << " 1. Add library item\n"
              << " 2. Display all items\n"
              << " 3. Search items\n"
              << " 4. Borrow item\n"
              << " 5. Return item\n"
              << " 6. Delete item\n"
              << " 7. Sort items by title\n"
              << " 8. Generate report\n"
              << " 9. Save library data\n"
              << "10. Load library data\n"
              << "11. Add user account\n"
              << "12. Display users\n"
              << "13. View waiting list\n"
              << " 0. Exit\n"
              << "=====================================\n";
}

int readUniqueItemId(const Library& library) {
    while (true) {
        int suggested = library.getNextItemId();
        std::cout << "Suggested ID: " << suggested << '\n';
        int chosenId = readInt("Enter ID (0 to use suggested): ");
        if (chosenId == 0) {
            chosenId = suggested;
        }
        if (chosenId <= 0) {
            std::cout << "Invalid ID. ID must be a positive number.\n";
            continue;
        }
        if (library.itemExists(chosenId)) {
            std::cout << "Invalid ID. An item with ID " << chosenId
                      << " already exists. Please enter a unique ID.\n";
            continue;
        }
        return chosenId;
    }
}

int readItemType() {
    while (true) {
        std::cout << "Item type: 1-Book  2-Magazine  3-DVD  4-Research Paper\n";
        int type = readInt("Choose type: ");
        if (type >= 1 && type <= 4) {
            return type;
        }
        std::cout << "Invalid item type. Enter 1, 2, 3, or 4.\n";
    }
}

// asks user for fields and makes the right type (Book, DVD, etc)
std::unique_ptr<LibraryItem> createItem(int id, int type) {
    if (id <= 0) {
        throw std::invalid_argument("Item ID must be positive.");
    }

    std::string title = readNonEmptyLine("Title: ");
    int year = readPublicationYear();

    switch (type) {
        case 1: {
            std::string author = readNonEmptyLine("Author: ");
            int pages = readPositiveInt("Pages: ");
            std::string genre = readNonEmptyLine("Genre: ");
            return std::make_unique<Book>(id, title, author, year, pages, genre);
        }
        case 2: {
            std::string publisher = readNonEmptyLine("Publisher: ");
            int issue = readPositiveInt("Issue number: ");
            std::string month = readNonEmptyLine("Month: ");
            return std::make_unique<Magazine>(id, title, publisher, year, issue, month);
        }
        case 3: {
            std::string director = readNonEmptyLine("Director: ");
            int duration = readPositiveInt("Duration (minutes): ");
            std::string rating = readNonEmptyLine("Age rating: ");
            return std::make_unique<DVD>(id, title, director, year, duration, rating);
        }
        case 4: {
            std::string author = readNonEmptyLine("Author: ");
            std::string journal = readNonEmptyLine("Journal/Conference: ");
            std::string doi = readNonEmptyLine("DOI: ");
            return std::make_unique<ResearchPaper>(id, title, author, year, journal, doi);
        }
        default:
            throw std::invalid_argument("Invalid item type selected.");
    }
}

// menu option 3 - pick how to search
void searchLibraryItems(Library& library) {
    std::cout << "\n--- Search Library Items ---\n"
              << " 1. Search by ID\n"
              << " 2. Search by title keyword\n"
              << " 3. Search by creator\n"
              << " 4. Search by publication year\n"
              << " 5. Search by item type\n";

    int option = readInt("Choose search option: ");

    switch (option) {
        case 1: {
            int id = readInt("Enter item ID: ");
            library.searchById(id);
            break;
        }
        case 2: {
            std::string keyword = readNonEmptyLine("Enter title keyword: ");
            library.searchByTitle(keyword);
            break;
        }
        case 3: {
            std::string keyword = readNonEmptyLine("Enter creator keyword: ");
            library.searchByCreator(keyword);
            break;
        }
        case 4: {
            int year = readPublicationYear();
            library.searchByYear(year);
            break;
        }
        case 5: {
            std::cout << "Examples: Book, Magazine, DVD, Research, Paper\n";
            std::string typeKeyword = readNonEmptyLine("Enter item type keyword: ");
            library.searchByType(typeKeyword);
            break;
        }
        default:
            throw std::invalid_argument("Invalid search option.");
    }
}

void loadLibraryData(Library& library, const std::string& filename) {
    std::cout << "\n--- Load Items from File ---\n";
    library.load(filename);
}

void saveLibraryData(Library& library, const std::string& filename) {
    std::cout << "\n--- Save Items to File ---\n";
    library.save(filename);
}

void sortLibraryItems(Library& library) {
    std::cout << "\n--- Sort Library Items ---\n"
              << " 1. Sort by title\n"
              << " 2. Sort by publication year\n"
              << " 3. Sort by item type\n"
              << " 4. Sort by availability status\n";

    int option = readInt("Choose sort option: ");

    ItemSortField field;
    switch (option) {
        case 1:
            field = ItemSortField::Title;
            break;
        case 2:
            field = ItemSortField::Year;
            break;
        case 3:
            field = ItemSortField::Type;
            break;
        case 4:
            field = ItemSortField::Availability;
            break;
        default:
            throw std::invalid_argument("Invalid sort option. Choose 1, 2, 3, or 4.");
    }

    library.sortAndDisplay(field);
}

void deleteLibraryItem(Library& library) {
    std::cout << "\n--- Delete Item ---\n";

    if (library.isEmpty()) {
        std::cout << "Collection is empty. No items to delete.\n";
        return;
    }

    library.displayAllNumbered();

    std::cout << "Delete by: 1-ID  2-Displayed index\n";
    int choice = readInt("Choose option: ");

    if (choice == 1) {
        int itemId = readInt("Enter item ID to delete: ");
        library.deleteItemById(itemId);
    } else if (choice == 2) {
        int index = readPositiveInt("Enter displayed index to delete: ");
        library.deleteItemByDisplayIndex(index);
    } else {
        throw std::invalid_argument("Invalid delete option. Choose 1 or 2.");
    }
}

void returnLibraryItem(Library& library) {
    std::cout << "\n--- Return Item ---\n";
    int itemId = readPositiveInt("Enter item ID: ");
    int overdueDays = readNonNegativeInt("Enter number of overdue days (0 if on time): ");
    library.returnItem(itemId, overdueDays);
}

void borrowLibraryItem(Library& library) {
    std::cout << "\n--- Borrow Item ---\n";
    int itemId = readPositiveInt("Enter item ID: ");
    int userId = readPositiveInt("Enter borrower user ID: ");
    int year = readInt("Borrow date year: ");
    int month = readInt("Borrow date month (1-12): ");
    int day = readInt("Borrow date day: ");
    Date borrowDate{year, month, day};
    library.borrowItem(itemId, userId, borrowDate);
}

void addLibraryItem(Library& library) {
    std::cout << "\n--- Add New Library Item ---\n";

    const int id = readUniqueItemId(library);
    const int type = readItemType();

    std::unique_ptr<LibraryItem> item = createItem(id, type);

    if (library.itemExists(id)) {
        throw DuplicateIdException("ID already exists. Item was not added.");
    }

    library.addItem(std::move(item));
}

void addUser(Library& library) {
    std::cout << "Account type: 1-Student  2-Teacher\n";
    int type = readInt("Choose type: ");
    std::string name = readNonEmptyLine("Name: ");
    std::string email = readNonEmptyLine("Email: ");

    if (type == 1) {
        library.addStudent(name, email);
    } else if (type == 2) {
        library.addTeacher(name, email);
    } else {
        throw std::invalid_argument("Invalid account type.");
    }
}

}  // namespace

int main() {
    Library library;
    const std::string dataFile = "library_data.txt";
    const std::string reportFile = "library_report.txt";

    std::cout << "Welcome to the Library Management System\n";

    // main loop - show menu until user picks 0
    while (true) {
        try {
            printMenu();
            int choice = readInt("Enter choice: ");

            if (choice == 0) {
                std::cout << "Goodbye!\n";
                break;
            }

            switch (choice) {
                case 1:
                    addLibraryItem(library);
                    break;
                case 2:
                    library.displayAll();
                    break;
                case 3:
                    searchLibraryItems(library);
                    break;
                case 4:
                    borrowLibraryItem(library);
                    break;
                case 5:
                    returnLibraryItem(library);
                    break;
                case 6:
                    deleteLibraryItem(library);
                    break;
                case 7:
                    sortLibraryItems(library);
                    break;
                case 8:
                    library.generateReport();
                    library.exportReport(reportFile);
                    break;
                case 9:
                    saveLibraryData(library, dataFile);
                    break;
                case 10:
                    loadLibraryData(library, dataFile);
                    break;
                case 11:
                    addUser(library);
                    break;
                case 12:
                    library.displayUsers();
                    break;
                case 13: {
                    int itemId = readInt("Item ID: ");
                    library.displayWaitingList(itemId);
                    break;
                }
                default:
                    std::cout << "Invalid menu choice.\n";
            }
        } catch (const LibraryException& ex) {  // library errors - menu keeps running
            std::cout << "Library error: " << ex.what() << '\n';
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }

    return 0;
}
