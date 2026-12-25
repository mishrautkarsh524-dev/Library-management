📚 Library Management System

1. Project Description

Library Management System is a simple console-based application developed using C++. It helps manage books and student records in a library. It allows management to add, update, delete and search books. Students can register, log in, search books, issue books and return them.

2. Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling
- VS Code
- C++ Compiler (G++)

3. Main Features

Management

- Management Login
- Add New Books
- Display All Books
- Search Books by ID or Title
- Update Book Details
- Delete Books
- View Student Records

Student

- Student Registration
- Student Login
- Display Available Books
- Search Books
- Issue Books
- Return Books
- View My Issued Books

4. OOP Concepts Used

- Class and Object: Used to create Book, Library, Person, Student and Admin classes.
- Encapsulation: Book and student data is managed through class methods.
- Inheritance: Student and Admin inherit from the Person class.
- Polymorphism: Virtual function "show()" is overridden in Student and Admin.
- Abstraction: Person is an abstract class.
- Constructor and Destructor: Used in the Book and Person classes.
- Function Overloading: Search function works with both Book ID and Book Title.

5. File Handling

The application uses two files to store data:

- "library.txt" – Stores book information and issue status.
- "students.txt" – Stores student registration details.

Data remains saved even after closing the program.

6. Management Login

- Username: admin01
- Password: admin123

7. How to Run the Project

1. Install a C++ compiler and VS Code.

2. Open the project folder in VS Code.

3. Open the terminal.

4. Compile the program using:
   
   "g++ -std=c++11 main.cpp -o library.exe"

5. Run the program using:
   
   ".\library.exe"

8. Book Limit

The system can store a maximum of 100 books.

9. Conclusion

This project makes basic library operations easier and faster. It reduces manual record keeping and demonstrates the practical use of Object-Oriented Programming and file handling in C++.