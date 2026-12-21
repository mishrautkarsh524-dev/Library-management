📚 Library Management System

1. Project Overview

The Library Management System is a menu-driven console application developed using C++. It helps manage library books, student accounts, book issuing, book returning and fine calculation.

This project is developed using Object-Oriented Programming (OOP) concepts in C++.

2. Objectives

- To manage library books digitally.
- To register and login students.
- To allow students to search and issue books.
- To manage book returns and due dates.
- To calculate fines for late book returns.
- To store records permanently using file handling.

3. Features

Student Features

- Student Registration
- Student Login
- View Available Books
- Search Books
- Issue Books
- Return Books
- View My Issued Books

Management Features

- Management Login
- Add New Books
- Display All Books
- Search Books
- Update Book Details
- Delete Books
- View Student Records

Additional Features

- Automatic due date calculation (14 days).
- Fine calculation for late returns (₹5 per day).
- Input validation.
- File handling for permanent data storage.
- Exception handling.

4. Technologies Used

- Programming Language: C++
- Concepts: Object-Oriented Programming
- Compiler: GCC (g++)
- IDE: Visual Studio Code
- Storage: Text Files

5. OOP Concepts Used

Concept| Implementation
Class and Object| Person, Student, Book, Library
Inheritance| Student inherits Person
Encapsulation| Private data members
Abstraction| Abstract Person class
Polymorphism| Virtual display() function
Constructor| Book constructors
Function Overloading| Multiple search functions
File Handling| fstream
Exception Handling| try-catch

6. Login Details

Management Login

- Username: "admin"
- Password: "admin123"

Student Login

Students must register first using the Student Registration option.

7. How to Run the Project

Step 1: Open the Project

Open the project folder in Visual Studio Code.

Step 2: Compile the Program

Open the terminal and enter:

g++ -std=c++11 main.cpp -o library.exe

Step 3: Run the Program

.\library.exe

8. Data Storage

The project uses two text files:

- "library.txt" – Stores book details, issue status, borrower ID, issue date, due date and fine.
- "students.txt" – Stores student registration details.

These files are created automatically when the program saves data.

9. Working of the Project

1. Student registers with an ID, name and password.
2. Management logs in and adds books to the library.
3. Student logs in and searches for available books.
4. Student issues a book using its Book ID.
5. The system calculates the due date automatically.
6. Student returns the book.
7. If the book is returned late, a fine is calculated automatically.

10. Future Improvements

- Web-based user interface.
- Database integration.
- Password encryption.
- Admin dashboard.
- Online book reservation.
- Email notifications for due dates.

11. Conclusion

The Library Management System makes basic library operations easier and faster. It reduces manual record keeping and demonstrates the practical use of C++ and Object-Oriented Programming concepts.

---

Project Type: College OOP Project
Language: C++
Application: Console-Based Library Management System