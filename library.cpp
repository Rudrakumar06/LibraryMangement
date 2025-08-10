#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <conio.h>
#include <stdlib.h>
#include <algorithm>
#include <limits>
#include <stdexcept>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    string category;
    int quantity;

    Book(int i, string t, string a, string c, int q = 1)
        : id(i), title(t), author(a), category(c), quantity(q) {}
};

class Library {
private:
    vector<Book> books;
    vector<pair<int, string>> issuedBooks; // multiple issued copies

    const string booksFile = "books.txt";
    const string issuedFile = "issued.txt";

public:
    Library() {
        try {
            loadBooksFromFile();
            loadIssuedFromFile();
        } catch (const exception& e) {
            cerr << "Error loading data: " << e.what() << "\n";
        }
    }
// Function to add book
    void addBook(int id, string title, string author, string category, int quantity) {
    if (id <= 0 || quantity < 0) {
        cout << "Invalid ID or quantity.\n";
        pauseScreen();
        return;
    }

    // Check if a book with the same ID already exists
    for (const auto& book : books) {
        if (book.id == id) {
            cout << "A book with ID " << id << " already exists. Please use a different ID.\n";
            pauseScreen();
            return;
        }
    }

    books.push_back(Book(id, title, author, category, quantity));
    saveBooksToFile();
    cout << "Book added successfully!\n";
    pauseScreen();
}

// Function to display book
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available in the library.\n";
            pauseScreen();
            return;
        }
        vector<Book> sortedBooks = books;
        sort(sortedBooks.begin(), sortedBooks.end(), [](const Book &a, const Book &b) {
            return a.id < b.id;
        });

        cout << "\nAvailable Books (sorted by ID):\n";
        for (const auto& book : sortedBooks) {
            cout << "ID: " << book.id
                 << ", Title: " << book.title
                 << ", Author: " << book.author
                 << ", Category: " << book.category
                 << ", Quantity: " << book.quantity
                 << ", Status: " << (book.quantity > 0 ? "Available" : "Out of Stock")
                 << "\n";
        }
        pauseScreen();
    }
// Function to issue book
    void issueBook(int id, string userName) {
        for (auto& book : books) {
            if (book.id == id) {
                if (book.quantity <= 0) {
                    cout << "Sorry, this book is currently out of stock.\n";
                } else {
                    book.quantity--;
                    issuedBooks.push_back({id, userName});
                    saveBooksToFile();
                    saveIssuedToFile();
                    cout << "Book issued successfully to " << userName << "!\n";
                }
                pauseScreen();
                return;
            }
        }
        cout << "Book with ID " << id << " not found.\n";
        pauseScreen();
    }
// Function to return Issued Book
// Note: User can Take only one book of any category each time he/she visits the library
    void returnBook(int id, string userName) {
        for (auto& book : books) {
            if (book.id == id) {
                auto it = find_if(issuedBooks.begin(), issuedBooks.end(),
                                  [&](const pair<int,string>& p) {
                                      return p.first == id && p.second == userName;
                                  });
                if (it != issuedBooks.end()) {
                    issuedBooks.erase(it);
                    book.quantity++;
                    saveBooksToFile();
                    saveIssuedToFile();
                    cout << "Book returned successfully!\n";
                } else {
                    cout << "No record found for this book issued to " << userName << ".\n";
                }
                pauseScreen();
                return;
            }
        }
        cout << "Book with ID " << id << " not found.\n";
        pauseScreen();
    }
// Function to Search Book by Category
    void searchBookByCategory(string category) {
        bool found = false;
        for (const auto& book : books) {
            if (book.category == category) {
                cout << "ID: " << book.id
                     << ", Title: " << book.title
                     << ", Author: " << book.author
                     << ", Quantity: " << book.quantity
                     << ", Status: " << (book.quantity > 0 ? "Available" : "Out of Stock")
                     << "\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No books found in the category: " << category << "\n";
        }
        pauseScreen();
    }
// Function to Display issued boook by students
    void displayIssuedBooks() {
        if (issuedBooks.empty()) {
            cout << "No books are currently issued.\n";
            pauseScreen();
            return;
        }
        cout << "\nIssued Books:\n";
        for (const auto& entry : issuedBooks) {
            cout << "Book ID: " << entry.first << ", Issued to: " << entry.second << "\n";
        }
        pauseScreen();
    }

private:
// File handling function
    void saveBooksToFile() {
        ofstream out(booksFile);
        if (!out) throw runtime_error("Failed to open books file for writing.");
        for (const auto& book : books) {
            out << book.id << "|" << book.title << "|" << book.author << "|"
                << book.category << "|" << book.quantity << "\n";
        }
    }
// File handling function
    void loadBooksFromFile() {
        ifstream in(booksFile);
        if (!in) return;
        books.clear();
        string line;
        while (getline(in, line)) {
            try {
                stringstream ss(line);
                string idStr, title, author, category, quantityStr;
                getline(ss, idStr, '|');
                getline(ss, title, '|');
                getline(ss, author, '|');
                getline(ss, category, '|');
                getline(ss, quantityStr, '|');

                int id = stoi(idStr);
                int quantity = stoi(quantityStr);

                books.push_back(Book(id, title, author, category, quantity));
            } catch (...) {
                cerr << "Skipping corrupted book entry: " << line << "\n";
            }
        }
    }
// File handling function
    void saveIssuedToFile() {
        ofstream out(issuedFile);
        if (!out) throw runtime_error("Failed to open issued file for writing.");
        for (const auto& entry : issuedBooks) {
            out << entry.first << "|" << entry.second << "\n";
        }
    }
// File handling function
    void loadIssuedFromFile() {
        ifstream in(issuedFile);
        if (!in) return;
        issuedBooks.clear();
        string line;
        while (getline(in, line)) {
            try {
                stringstream ss(line);
                string idStr, userName;
                getline(ss, idStr, '|');
                getline(ss, userName, '|');

                int id = stoi(idStr);
                issuedBooks.push_back({id, userName});
            } catch (...) {
                cerr << "Skipping corrupted issued entry: " << line << "\n";
            }
        }
    }
// Function to clear screen 
    void pauseScreen() {
        cout << "Press any key to continue...";
        getch();
        system("cls || clear");
    }
};
// Function to confirm terminate of program
int confirmQuit() {
    char choice;
    while (true) {
        cout << "Do you really want to quit? (y/n): ";
        cin >> choice;
        if (choice == 'y') return 1;
        if (choice == 'n') return 0;
        cout << "Invalid option!\n";
    }
}
// Function that ensures input given by user is number
int getValidatedInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        else {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    Library library;
    int choice;
    string title, author, category, userName;

    while (true) {
        cout << "\nLibrary Management System\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Books by Category\n";
        cout << "6. Display Issued Books\n";
        cout << "7. Exit\n";
        choice = getValidatedInt("Enter your choice: ");

        switch (choice) {
        case 1: {
            system("cls || clear");
            int id = getValidatedInt("Enter book ID: ");
            cin.ignore();
            cout << "Enter book title: ";
            getline(cin, title);
            cout << "Enter book author: ";
            getline(cin, author);
            cout << "Enter book category: ";
            getline(cin, category);
            int quantity = getValidatedInt("Enter quantity: ");
            library.addBook(id, title, author, category, quantity);
            break;
        }
        case 2:
            system("cls || clear");
            library.displayBooks();
            break;
        case 3: {
            system("cls || clear");
            int id = getValidatedInt("Enter book ID to issue: ");
            cin.ignore();
            cout << "Enter user name: ";
            getline(cin, userName);
            library.issueBook(id, userName);
            break;
        }
        case 4: {
            system("cls || clear");
            int id = getValidatedInt("Enter book ID to return: ");
            cin.ignore();
            cout << "Enter user name: ";
            getline(cin, userName);
            library.returnBook(id, userName);
            break;
        }
        case 5:
            system("cls || clear");
            cout << "Enter category to search: ";
            cin.ignore();
            getline(cin, category);
            library.searchBookByCategory(category);
            break;
        case 6:
            system("cls || clear");
            library.displayIssuedBooks();
            break;
        case 7:
            system("cls || clear");
            if (confirmQuit()) return 0;
            system("cls || clear");
            break;
        default:
            system("cls || clear");
            cout << "Invalid choice. Please try again.\n";
        }
    }
}
   