# Library Management System (Single File Backup)

A modern, console-based Library Management System written in C++. This is the standalone version of the project, contained entirely within one file for easy distribution and backup.

## Features

- **Standalone**: Everything (classes, logic, and UI) is in a single `.cpp` file.
- **Modern C++**: Uses `std::string`, `std::vector`, and modern memory management.
- **Improved UI**: Clean menu, table-based display, and clear-screen functionality.
- **Robust Data Handling**: Saves books to `data/books.txt` using a custom serialization format.
- **Input Validation**: Prevents crashes from invalid inputs (e.g., entering text for an ID).

## Prerequisites

- A C++ compiler (e.g., `g++` or `clang++`).
- A `data/` directory in the same folder as the executable.

## How to Use

### 1. Compilation
You can compile the standalone file using `g++`:
```bash
g++ -o library library_backup.cpp
```

### 2. Run the Application
```bash
./library
```

## Menu Options

1. **Add New Book**: Prompts for ID, Title, and Author.
2. **Display All Books**: Shows all books in a formatted table.
3. **Search Book by ID**: Find a specific book by its ID.
4. **Issue Book**: Marks a book as issued.
5. **Return Book**: Marks a book as available.
6. **Exit**: Saves all changes and closes the application.

## License

This project is licensed under the [MIT License](LICENSE).
