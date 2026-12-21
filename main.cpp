#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <stdexcept>
using namespace std;

bool leap(int y){return y%400==0||(y%4==0&&y%100!=0);}
int monthDays(int m,int y){
    int a[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return m==2&&leap(y)?29:a[m-1];
}
int toDays(int d,int m,int y){
    int n=365*(y-1)+(y-1)/4-(y-1)/100+(y-1)/400;
    for(int i=1;i<m;i++) n+=monthDays(i,y);
    return n+d;
}
void printDate(int n){
    int y=1,m=1;
    while(n>(leap(y)?366:365)) n-=leap(y++)?366:365;
    while(n>monthDays(m,y)) n-=monthDays(m++,y);
    cout<<n<<"/"<<m<<"/"<<y;
}
int getInt(string msg){
    int x; cout<<msg;
    if(!(cin>>x)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        throw runtime_error("Invalid input!");
    }
    return x;
}
int getDate(){
    int d=getInt("Day: "),m=getInt("Month: "),y=getInt("Year: ");
    if(y<1||y>9990||m<1||m>12||d<1||d>monthDays(m,y))
        throw invalid_argument("Invalid date!");
    return toDays(d,m,y);
}

class Person{
protected:
    string name;
public:
    virtual void display()=0;
    virtual ~Person(){}
};

class Student:public Person{
    int id;
    string password;
public:
    Student():id(0){}
    int getID(){return id;}
    void display() override{
        cout<<"Student ID: "<<id<<"\nName: "<<name<<endl;
    }
    void registerStudent(){
        id=getInt("Create Student ID: ");
        if(id<=0) throw runtime_error("Invalid ID!");
        ifstream f("students.txt"); string line;
        while(getline(f,line)){
            stringstream ss(line); int old; ss>>old;
            if(old==id) throw runtime_error("ID already exists!");
        }
        cout<<"Name: "; getline(cin>>ws,name);
        cout<<"Create Password: "; getline(cin>>ws,password);
        if(password.empty()) throw runtime_error("Empty password!");
        ofstream out("students.txt",ios::app);
        out<<id<<"|"<<password<<"|"<<name<<endl;
        cout<<"Registration Successful!\n";
    }
    bool login(){
        id=getInt("Student ID: ");
        cout<<"Password: "; getline(cin>>ws,password);
        ifstream f("students.txt"); string line,a,b,n;
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,a,'|'); getline(ss,b,'|'); getline(ss,n);
            if(a==to_string(id)&&b==password){
                name=n; cout<<"Welcome "<<name<<"!\n"; return true;
            }
        }
        cout<<"Invalid Login!\n"; return false;
    }
    static void records(){
        ifstream f("students.txt"); string line,a,b,n;
        cout<<"\n--- STUDENT RECORDS ---\n";
        while(getline(f,line)){
            stringstream ss(line);
            getline(ss,a,'|'); getline(ss,b,'|'); getline(ss,n);
            cout<<"ID: "<<a<<" Name: "<<n<<endl;
        }
    }
};

class Book{
    int id,issueDate,dueDate,borrower,fine;
    string title;
    bool issued;
public:
    Book():id(0),issueDate(0),dueDate(0),borrower(0),fine(0),issued(false){}
    Book(int i,string t,bool s=false,int a=0,int d=0,int b=0,int f=0)
    :id(i),title(t),issued(s),issueDate(a),dueDate(d),borrower(b),fine(f){}
    int getID(){return id;}
    string getTitle(){return title;}
    bool isIssued(){return issued;}
    int getIssueDate(){return issueDate;}
    int getDueDate(){return dueDate;}
    int getBorrower(){return borrower;}
    int getFine(){return fine;}
    void update(string t){title=t;}
    void display(){
        cout<<"\nID: "<<id<<"\nTitle: "<<title
            <<"\nStatus: "<<(issued?"Issued":"Available");
        if(issued){
            cout<<"\nDue Date: "; printDate(dueDate);
            cout<<"\nStudent ID: "<<borrower;
        }
        cout<<"\nFine: Rs."<<fine<<endl;
    }
    void issue(int date,int sid){
        if(issued) throw runtime_error("Already issued!");
        issued=true; issueDate=date; dueDate=date+14;
        borrower=sid; fine=0;
        cout<<"Due Date: "; printDate(dueDate); cout<<endl;
    }
    void giveBack(int date,int sid){
        if(!issued) throw runtime_error("Book is available!");
        if(borrower!=sid) throw runtime_error("Not your book!");
        if(date<issueDate) throw runtime_error("Invalid return date!");
        fine=date>dueDate?(date-dueDate)*5:0;
        cout<<"Fine: Rs."<<fine<<endl;
        issued=false; issueDate=dueDate=borrower=0;
    }
};

class Library{
    Book books[50];
    int count=0;
    int find(int id){
        for(int i=0;i<count;i++)
            if(books[i].getID()==id) return i;
        return -1;
    }
    void save(){
        ofstream f("library.txt");
        if(!f) throw runtime_error("File error!");
        for(int i=0;i<count;i++)
            f<<books[i].getID()<<"|"<<books[i].isIssued()<<"|"
             <<books[i].getIssueDate()<<"|"<<books[i].getDueDate()<<"|"
             <<books[i].getBorrower()<<"|"<<books[i].getFine()<<"|"
             <<books[i].getTitle()<<endl;
    }
    void load(){
        ifstream f("library.txt"); string line,a,b,c,d,e,g,t;
        while(count<50&&getline(f,line)){
            stringstream ss(line);
            getline(ss,a,'|'); getline(ss,b,'|'); getline(ss,c,'|');
            getline(ss,d,'|'); getline(ss,e,'|'); getline(ss,g,'|');
            getline(ss,t);
            if(!a.empty())
                books[count++]=Book(stoi(a),t,stoi(b),stoi(c),
                                    stoi(d),stoi(e),stoi(g));
        }
    }
public:
    Library(){load();}
    void add(){
        if(count==50) throw runtime_error("Library full!");
        int id=getInt("Book ID: ");
        if(id<=0||find(id)!=-1) throw runtime_error("Invalid/Duplicate ID!");
        string t; cout<<"Book Name: "; getline(cin>>ws,t);
        if(t.empty()) throw runtime_error("Empty title!");
        books[count++]=Book(id,t); save(); cout<<"Book Added!\n";
    }
    void display(){
        if(!count) cout<<"No Books!\n";
        for(int i=0;i<count;i++) books[i].display();
    }
    void search(int id){
        int p=find(id);
        if(p<0) cout<<"Book Not Found!\n"; else books[p].display();
    }
    void search(string t){
        bool found=false;
        for(int i=0;i<count;i++)
            if(books[i].getTitle()==t){books[i].display(); found=true;}
        if(!found) cout<<"Book Not Found!\n";
    }
    void searchMenu(){
        int c=getInt("1.ID  2.Title: ");
        if(c==1) search(getInt("Book ID: "));
        else if(c==2){
            string t; cout<<"Title: "; getline(cin>>ws,t); search(t);
        }else cout<<"Invalid Choice!\n";
    }
    void update(){
        int p=find(getInt("Book ID: "));
        if(p<0) throw runtime_error("Book not found!");
        string t; cout<<"New Title: "; getline(cin>>ws,t);
        if(t.empty()) throw runtime_error("Empty title!");
        books[p].update(t); save(); cout<<"Updated!\n";
    }
    void remove(){
        int p=find(getInt("Book ID: "));
        if(p<0) throw runtime_error("Book not found!");
        if(books[p].isIssued()) throw runtime_error("Book is issued!");
        for(int i=p;i<count-1;i++) books[i]=books[i+1];
        count--; save(); cout<<"Deleted!\n";
    }
    void issue(int sid){
        int p=find(getInt("Book ID: "));
        if(p<0) throw runtime_error("Book not found!");
        cout<<"Issue Date:\n"; books[p].issue(getDate(),sid);
        save();
    }
    void giveBack(int sid){
        int p=find(getInt("Book ID: "));
        if(p<0) throw runtime_error("Book not found!");
        cout<<"Return Date:\n"; books[p].giveBack(getDate(),sid);
        save();
    }
    void myBooks(int sid){
        bool found=false;
        for(int i=0;i<count;i++)
            if(books[i].isIssued()&&books[i].getBorrower()==sid){
                books[i].display(); found=true;
            }
        if(!found) cout<<"No issued books!\n";
    }
};

bool managementLogin(){
    string u,p;
    cout<<"Username: "; getline(cin>>ws,u);
    cout<<"Password: "; getline(cin>>ws,p);
    return u=="admin01"&&p=="admin123";
}

int main(){
    Library lib; int choice=-1;
    do{
        cout<<"\n===== LIBRARY MANAGEMENT =====";
        cout<<"\n1.Student Register\n2.Student Login";
        cout<<"\n3.Management Login\n0.Exit\n";
        try{
            choice=getInt("Choice: ");
            if(choice==1){
                Student s; s.registerStudent();
            }
            else if(choice==2){
                Student s;
                if(s.login()){
                    Person *p=&s; p->display();
                    int c=-1;
                    do{
                        cout<<"\n1.Display Books\n2.Search Book";
                        cout<<"\n3.Issue Book\n4.Return Book";
                        cout<<"\n5.My Books\n0.Logout\n";
                        c=getInt("Choice: ");
                        try{
                            switch(c){
                                case 1: lib.display(); break;
                                case 2: lib.searchMenu(); break;
                                case 3: lib.issue(s.getID()); break;
                                case 4: lib.giveBack(s.getID()); break;
                                case 5: lib.myBooks(s.getID()); break;
                                case 0: cout<<"Logged Out!\n"; break;
                                default: cout<<"Invalid Choice!\n";
                            }
                        }catch(const exception &e){cout<<"Error: "<<e.what()<<endl;}
                    }while(c!=0);
                }
            }
            else if(choice==3){
                if(managementLogin()){
                    int c=-1;
                    do{
                        cout<<"\n--- MANAGEMENT MENU ---";
                        cout<<"\n1.Add Book\n2.Display Books\n3.Search Book";
                        cout<<"\n4.Update Book\n5.Delete Book\n6.Student Records";
                        cout<<"\n0.Logout\n";
                        c=getInt("Choice: ");
                        try{
                            switch(c){
                                case 1: lib.add(); break;
                                case 2: lib.display(); break;
                                case 3: lib.searchMenu(); break;
                                case 4: lib.update(); break;
                                case 5: lib.remove(); break;
                                case 6: Student::records(); break;
                                case 0: cout<<"Logged Out!\n"; break;
                                default: cout<<"Invalid Choice!\n";
                            }
                        }catch(const exception &e){cout<<"Error: "<<e.what()<<endl;}
                    }while(c!=0);
                }else cout<<"Wrong Login!\n";
            }
            else if(choice!=0) cout<<"Invalid Choice!\n";
        }catch(const exception &e){cout<<"Error: "<<e.what()<<endl;}
    }while(choice!=0);
    cout<<"Thank You!\n";
    return 0;
}