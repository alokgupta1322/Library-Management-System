#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

// ==========================================
// Book Class Definition
// ==========================================
class Book {
private:
    int id;
    std::string title;
    std::string author;
    bool issued;

public:
    Book() : id(0), title(""), author(""), issued(false) {}
    Book(int id, std::string title, std::string author, bool issued = false)
        : id(id), title(title), author(author), issued(issued) {}

    void input() {
        std::cout << "Enter Book ID: ";
        while (!(std::cin >> id)) {
            std::cout << "Invalid input. Please enter a numeric ID: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Enter Book Title: ";
        std::getline(std::cin, title);

        std::cout << "Enter Author Name: ";
        std::getline(std::cin, author);

        issued = false;
    }

    void display() const {
        std::cout << "| " << std::setw(5) << id 
                  << " | " << std::setw(20) << (title.length() > 20 ? title.substr(0, 17) + "..." : title)
                  << " | " << std::setw(20) << (author.length() > 20 ? author.substr(0, 17) + "..." : author)
                  << " | " << std::setw(10) << (issued ? "Issued" : "Available") << " |" << std::endl;
    }

    int getId() const { return id; }
    bool isIssued() const { return issued; }
    void setIssued(bool status) { issued = status; }

    void serialize(std::ostream& out) const {
        out << id << "\n" << title << "\n" << author << "\n" << issued << "\n";
    }

    void deserialize(std::istream& in) {
        in >> id;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(in, title);
        std::getline(in, author);
        in >> issued;
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
};

// ==========================================
// LibraryManager Class Definition
// ==========================================
class LibraryManager {
private:
    std::vector<Book> books;
    const std::string filename = "data/books.txt";

    void loadFromFile() {
        std::ifstream file(filename);
        if (!file) return;
        while (file.peek() != EOF) {
            Book b;
            b.deserialize(file);
            if (file) books.push_back(b);
        }
        file.close();
    }

    void saveToFile() {
        std::ofstream file(filename);
        if (!file) return;
        for (const auto& b : books) b.serialize(file);
        file.close();
    }

public:
    LibraryManager() { loadFromFile(); }
    ~LibraryManager() { saveToFile(); }

    void addBook() {
        Book b;
        b.input();
        auto it = std::find_if(books.begin(), books.end(), [&](const Book& item) {
            return item.getId() == b.getId();
        });
        if (it != books.end()) {
            std::cout << "Error: Book with ID " << b.getId() << " already exists!\n";
            return;
        }
        books.push_back(b);
        std::cout << "Book added successfully!\n";
    }

    void displayBooks() const {
        if (books.empty()) {
            std::cout << "No books in the library.\n";
            return;
        }
        std::cout << std::string(65, '-') << "\n";
        std::cout << "| " << std::setw(5) << "ID" << " | " << std::setw(20) << "Title" 
                  << " | " << std::setw(20) << "Author" << " | " << std::setw(10) << "Status" << " |\n";
        std::cout << std::string(65, '-') << "\n";
        for (const auto& b : books) b.display();
        std::cout << std::string(65, '-') << "\n";
    }

    void searchBook() const {
        int id;
        std::cout << "Enter Book ID to search: ";
        std::cin >> id;
        auto it = std::find_if(books.begin(), books.end(), [&](const Book& b) {
            return b.getId() == id;
        });
        if (it != books.end()) {
            std::cout << "Book Found:\n";
            it->display();
        } else std::cout << "Book not found!\n";
    }

    void issueBook() {
        int id;
        std::cout << "Enter Book ID to issue: ";
        std::cin >> id;
        auto it = std::find_if(books.begin(), books.end(), [&](const Book& b) {
            return b.getId() == id;
        });
        if (it != books.end()) {
            if (!it->isIssued()) {
                it->setIssued(true);
                std::cout << "Book issued successfully!\n";
            } else std::cout << "Book is already issued.\n";
        } else std::cout << "Book not found!\n";
    }

    void returnBook() {
        int id;
        std::cout << "Enter Book ID to return: ";
        std::cin >> id;
        auto it = std::find_if(books.begin(), books.end(), [&](const Book& b) {
            return b.getId() == id;
        });
        if (it != books.end()) {
            if (it->isIssued()) {
                it->setIssued(false);
                std::cout << "Book returned successfully!\n";
            } else std::cout << "Book was not issued.\n";
        } else std::cout << "Book not found!\n";
    }
};

// ==========================================
// UI Helpers & Main
// ==========================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnterToContinue() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

int main() {
    LibraryManager manager;
    int choice;
    do {
        clearScreen();
        std::cout << "==========================================\n";
        std::cout << "       LIBRARY MANAGEMENT SYSTEM          \n";
        std::cout << "==========================================\n";
        std::cout << "1. Add New Book\n2. Display All Books\n3. Search Book by ID\n4. Issue Book\n5. Return Book\n6. Exit\n";
        std::cout << "------------------------------------------\n";
        std::cout << "Enter your choice: ";
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            pressEnterToContinue();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (choice) {
            case 1: manager.addBook(); break;
            case 2: manager.displayBooks(); break;
            case 3: manager.searchBook(); break;
            case 4: manager.issueBook(); break;
            case 5: manager.returnBook(); break;
            case 6: std::cout << "Exiting system. Goodbye!\n"; break;
            default: std::cout << "Invalid choice! Please try again.\n";
        }
        if (choice != 6) pressEnterToContinue();
    } while (choice != 6);
    return 0;
}
