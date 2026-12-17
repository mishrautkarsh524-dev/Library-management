#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <stdexcept>
using namespace std;

// Date Functions
bool leap(int y) {
    return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
}

int monthDays(int m, int y) {
    int a[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    return m == 2 && leap(y) ? 29 : a[m-1];
}

int toDays(int d, int m, int y) {
    int n = 365*(y-1) + (y-1)/4 - (y-1)/100 + (y-1)/400;
    for (int i=1; i<m; i++) n += monthDays(i,y);
    return n+d;
}

void printDate(int n) {
    int y=1, m=1;
    while (n > (leap(y)?366:365)) n -= leap(y++)?366:365;
    while (n > monthDays(m,y)) n -= monthDays(m++,y);
    cout << n << "/" << m << "/" << y;
}

int getInt(string msg) {
    int x;
    cout << msg;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Invalid input!");
    }
    return x;
}

int getDate() {
    int d=getInt("Day: "), m=getInt("Month: "), y=getInt("Year: ");
    if (y<1 || y>9990 || m<1 || m>12 || d<1 || d>monthDays(m,y))
        throw invalid_argument("Invalid date!");
    return toDays(d,m,y);
}

// Abstract Base Class
class Person {
protected:
    string name;
public:
    virtual void display() = 0;
    virtual ~Person() {}
};

class Student : public Person {
public:
    void getName() {
        cout << "Enter Student Name: ";
        getline(cin >> ws, name);
    }

    void display() override {
        cout << "Student Name: " << name << endl;
    }
};

// Book Class
class Book {
private:
    int id, issueDate, dueDate;
    string title;
    bool issued;

public:
    Book() : id(0), issueDate(0), dueDate(0), issued(false) {}

    Book(int i, string t, bool s=false, int a=0, int b=0)
        : id(i), title(t), issued(s), issueDate(a), dueDate(b) {}

    ~Book() {}

    int getID() { return id; }
    string getTitle() { return title; }
    bool isIssued() { return issued; }

    void update(string t) { title=t; }

    void display() {
        cout << "\nID: " << id << "\nTitle: " << title
             << "\nStatus: " << (issued ? "Issued" : "Available");
        if (issued) {
            cout << "\nDue Date: ";
            printDate(dueDate);
        }
        cout << endl;
    }

    void issue(int date) {
        if (issued) throw runtime_error("Book already issued!");
        issued=true;
        issueDate=date;
        dueDate=date+14;
        cout << "Due Date: ";
        printDate(dueDate);
        cout << endl;
    }

    void giveBack(int date) {
        if (!issued) throw runtime_error("Book already available!");
        if (date<issueDate) throw invalid_argument("Return date is invalid!");
        cout << "Fine: Rs. " << (date>dueDate ? (date-dueDate)*5 : 0) << endl;
        issued=false;
        issueDate=dueDate=0;
    }
};

// Library Class
class Library {
private:
    Book books[50];
    int count=0;

    int find(int id) {
        for (int i=0; i<count; i++)
            if (books[i].getID()==id) return i;
        return -1;
    }

    void save() {
        ofstream f("library.txt");
        if (!f) throw runtime_error("Cannot save library file!");

        for (int i=0; i<count; i++)
            f << books[i].getID() << " " << books[i].isIssued()
              << " " << books[i].getTitle() << endl;
    }

    void load() {
        ifstream f("library.txt");
        int id, status;
        string title;

        while (count<50 && f >> id >> status) {
            getline(f >> ws, title);
            books[count++] = Book(id,title,status);
        }
    }

public:
    Library() { load(); }

    void add() {
        if (count==50) throw runtime_error("Library is full!");

        int id=getInt("Enter Book ID: ");
        if (id<=0 || find(id)!=-1)
            throw invalid_argument("Invalid or duplicate ID!");

        string title;
        cout << "Enter Book Name: ";
        getline(cin >> ws,title);
        if (title.empty()) throw invalid_argument("Empty title!");

        books[count++]=Book(id,title);
        save();
        cout << "Book Added!\n";
    }

    void display() {
        if (!count) cout << "No Books Available!\n";
        for (int i=0; i<count; i++) books[i].display();
    }

    // Function Overloading
    void search(int id) {
        int p=find(id);
        if (p==-1) cout << "Book Not Found!\n";
        else books[p].display();
    }

    void search(string title) {
        bool found=false;
        for (int i=0; i<count; i++)
            if (books[i].getTitle()==title) {
                books[i].display();
                found=true;
            }
        if (!found) cout << "Book Not Found!\n";
    }

    void update() {
        int id=getInt("Enter Book ID: ");
        int p=find(id);
        if (p==-1) throw runtime_error("Book not found!");

        string title;
        cout << "Enter New Title: ";
        getline(cin >> ws,title);
        if (title.empty()) throw invalid_argument("Empty title!");

        books[p].update(title);
        save();
        cout << "Book Updated!\n";
    }

    void remove() {
        int p=find(getInt("Enter Book ID: "));
        if (p==-1) throw runtime_error("Book not found!");
        if (books[p].isIssued()) throw runtime_error("Return book before deleting!");

        for (int i=p; i<count-1; i++) books[i]=books[i+1];
        count--;
        save();
        cout << "Book Deleted!\n";
    }

    void issue() {
        int p=find(getInt("Enter Book ID: "));
        if (p==-1) throw runtime_error("Book not found!");

        cout << "Enter Issue Date:\n";
        books[p].issue(getDate());
        save();
        cout << "Book Issued!\n";
    }

    void giveBack() {
        int p=find(getInt("Enter Book ID: "));
        if (p==-1) throw runtime_error("Book not found!");

        cout << "Enter Return Date:\n";
        books[p].giveBack(getDate());
        save();
        cout << "Book Returned!\n";
    }

    void searchMenu() {
        int ch=getInt("1. Search by ID\n2. Search by Title\nChoice: ");
        if (ch==1) search(getInt("Enter ID: "));
        else if (ch==2) {
            string t;
            cout << "Enter Title: ";
            getline(cin >> ws,t);
            search(t);
        }
        else cout << "Invalid Choice!\n";
    }
};

// Main Function
int main() {
    Library lib;
    Student s;

    cout << "===== LIBRARY MANAGEMENT SYSTEM =====\n";
    s.getName();

    // Runtime Polymorphism
    Person *p=&s;
    p->display();

    int choice;
    do {
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search Book";
        cout << "\n4. Update Book";
        cout << "\n5. Delete Book";
        cout << "\n6. Issue Book";
        cout << "\n7. Return Book";
        cout << "\n0. Exit\n";

        try {
            choice=getInt("Enter Choice: ");

            switch(choice) {
                case 1: lib.add(); break;
                case 2: lib.display(); break;
                case 3: lib.searchMenu(); break;
                case 4: lib.update(); break;
                case 5: lib.remove(); break;
                case 6: lib.issue(); break;
                case 7: lib.giveBack(); break;
                case 0: cout << "Thank You!\n"; break;
                default: cout << "Invalid Choice!\n";
            }
        }
        catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice!=0);

    return 0;
}