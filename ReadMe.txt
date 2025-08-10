
📚 Library Management System (C++)

📖 Overview
This is a console-based Library Management System written in C++.
It allows you to add books, issue and return books, search by category, and view issued books.
The system saves data to text files so your records remain even after closing the program.

⚙️ Features
- Add Books with ID, title, author, category, and quantity.
- Check Duplicate IDs — prevents adding books with an existing ID.
- Display Books Sorted by ID with availability status.
- Issue Books to multiple users (supports multiple copies).
- Return Books by specifying the correct user.
- Search Books by Category (case-sensitive).
- View Issued Books with Book ID and borrower names.
- Persistent Storage using:
  - books.txt — stores book details.
  - issued.txt — stores issued book records.

📂 File Structure
LibraryManagement/
    LibraryManagement.cpp   # Main program source code
    books.txt               # Stores all book records
    issued.txt              # Stores issued book records
    ReadMe.txt              # Program guide

🛠 Requirements
- C++ Compiler (e.g., g++, MinGW, or MSVC)
- Windows or Linux terminal (uses system("cls || clear") for screen clearing)

🚀 How to Run
1️⃣ Compile the program:
    g++ LibraryManagement.cpp -o LibraryManagement

2️⃣ Run the program:
    ./LibraryManagement

📋 Menu Options
1. Add Book
2. Display Books
3. Issue Book
4. Return Book
5. Search Books by Category
6. Display Issued Books
7. Exit

🖥 Usage Instructions
1. Add a Book
   - Enter unique book ID (must not already exist).
   - Enter title, author, category, and quantity.
   - The book will be saved in books.txt.

2. Display Books
   - Shows all books sorted by ID.
   - Displays status: Available or Out of Stock.

3. Issue a Book
   - Enter book ID and user name.
   - If available, quantity decreases and record is saved to issued.txt.

4. Return a Book
   - Enter book ID and user name.
   - If record exists, quantity increases and issued record is removed.

5. Search by Category
   - Enter category exactly as stored (case-sensitive match).

6. Display Issued Books
   - Shows a list of all issued books with borrower names.

7. Exit
   - Confirms before quitting.
   - Saves all changes.

⚠ Notes
- Book ID must be positive and quantity cannot be negative.
- Category search is case-sensitive.
- The system does not auto-correct spelling for categories or titles.
- Use unique IDs to avoid conflicts.

📌 Example Session
Library Management System
1. Add Book
2. Display Books
3. Issue Book
4. Return Book
5. Search Books by Category
6. Display Issued Books
7. Exit
Enter your choice: 1
Enter book ID: 101
Enter book title: C++ Basics
Enter book author: Bjarne Stroustrup
Enter book category: Programming
Enter quantity: 5
Book added successfully!
