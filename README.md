# 📚 Library Management System in C++

A complete console-based "Library Management System" developed using "Object-Oriented Programming" (OOP) concepts in "C++".

This project helps manage library operations such as:
- Adding books
- Removing books
- Updating book details
- Searching books
- Issuing books
- Returning books

The project also uses "file handling" to permanently store records.

---

# Project Description

The Library Management System is a menu-driven C++ application designed to simulate real-world library operations.

The system allows administrators to manage books and users to issue or return books efficiently.

All records are stored using text files, ensuring data persistence even after the program closes.

---

# OOP Concepts Used

| OOP Concept | Implementation |
|---|---|
| Classes & Objects | Book, User, Admin, Library |
| Constructors | Default & Parameterized Constructors |
| Encapsulation | Private Data Members with Getters & Setters |
| Inheritance | Admin inherits User |
| Polymorphism | Virtual Functions & Function Overriding |
| Abstraction | Library operations hidden through methods |

---

# Features Implemented

##  Admin Features
- Add New Books
- Remove Books
- Update Book Details
- View All Books

##  User Features
- Search Books
- Issue Books
- Return Books
- View Issued Books

##  System Features
- Unique Book IDs
- File Handling
- Persistent Data Storage
- Error Handling
- Input Validation
- Menu Driven Program

---

# Book Information

Each book contains:
- Book ID
- Book Name
- Author Name
- Quantity
- Availability Status

---

#  User Information

Each user contains:
- User ID
- User Name
- Issued Books List

---

# File Handling

The project uses:
- `books.txt` → stores all book records
- `issued.txt` → stores issued books records

Data remains saved after program termination.

---
# Screenshots

## Main Menu

![Main Menu](screenshots/Menu.png)

---

## Add Book

![Add Book](screenshots/AddBook1.png)
![Add Book](screenshots/AddBook2.png)
![Add Book](screenshots/AddBook3.png)

---

## View All Books

![View Books](screenshots/ViewBook.png)

---

## Issue Book

![Issue Book](screenshots/IssueBook.png)

---
## View Issued Books

![View Issued Book](screenshots/ViewIssuedBooks.png)

---

## Return Book

![Return Book](screenshots/ReturnBooks.png)

---