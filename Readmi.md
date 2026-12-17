Library Management System (C++)

Project Overview

The Library Management System is a menu-driven console application developed using C++. It helps manage books in a library through basic operations like adding, displaying, searching, updating, deleting, issuing, and returning books.

It uses Object-Oriented Programming (OOP) concepts and file handling to manage library records.

Objectives

- To manage library books easily.
- To reduce manual record keeping.
- To calculate late return fines automatically.
- To understand and implement OOP concepts in C++.

Technologies Used

- Language: C++
- Compiler: GCC / G++
- Concepts: Object-Oriented Programming
- Storage: File Handling ("library.txt")

Features

1. Add new books.
2. Display all available book records.
3. Search books by ID or title.
4. Update book details.
5. Delete books.
6. Issue books.
7. Return books.
8. Automatic due date calculation (14 days).
9. Late fine calculation (₹5 per extra day).
10. Save library records using file handling.

OOP Concepts Used

- Classes and Objects: Person, Student, Book and Library.
- Encapsulation: Private data members in the Book class.
- Inheritance: Student inherits from Person.
- Abstraction: Abstract Person class.
- Polymorphism: Virtual display() function.
- Constructors and Destructors: Used in classes.
- Function Overloading: Search books by ID or title.
- Exception Handling: try, catch and throw.

Fine Calculation

- Allowed borrowing period: 14 days.
- Fine after due date: ₹5 per extra day.
- No fine if the book is returned on or before the due date.

Example:

- Issue Date: 17/12/2026
- Due Date: 31/12/2026
- Return Date: 04/01/2027
- Late Fine: ₹20

Dates are entered manually in DD MM YYYY format.

How to Run

Step 1: Compile

g++ -std=c++11 main.cpp -o library.exe

Step 2: Run

./library.exe

For Windows:

.\library.exe

Project Files

Library-Management-System/
│
├── main.cpp
├── library.txt
└── README.md

"library.txt" is created automatically when book records are saved.

Sample Menu

===== LIBRARY MANAGEMENT SYSTEM =====

1. Add Book
2. Display Books
3. Search Book
4. Update Book
5. Delete Book
6. Issue Book
7. Return Book
0. Exit

Limitations

- The application is console-based.
- Dates are entered manually.
- The current file format does not preserve issue and due dates after restarting the program.

Future Scope

- Automatic date detection.
- Student login system.
- Admin login system.
- Database integration.
- Web-based library interface.

Conclusion

This project demonstrates how C++ and OOP concepts can be used to develop a simple Library Management System. It provides basic book management operations and a late fine calculation feature while improving understanding of file handling and object-oriented programming.