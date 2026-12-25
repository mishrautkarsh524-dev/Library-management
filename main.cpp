#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;

int input(string msg){
    int x; cout<<msg;
    if(!(cin>>x)){cin.clear();cin.ignore(10000,'\n');throw runtime_error("Invalid input!");}
    return x;
}
string text(string msg){string s;cout<<msg;getline(cin>>ws,s);return s;}

class Person{
protected: string name;
public: virtual void show()=0; virtual ~Person(){}
};

class Book{
    int id,student; string title; bool issued;
public:
    Book(int i=0,string t="",bool s=false,int st=0):id(i),student(st),title(t),issued(s){}
    ~Book(){}
    int getID(){return id;} string getTitle(){return title;}
    bool isIssued(){return issued;} int getStudent(){return student;}
    void show(){
        cout<<"\nID: "<<id<<"\nTitle: "<<title<<"\nStatus: "<<(issued?"Issued":"Available")<<endl;
        if(issued) cout<<"Student ID: "<<student<<endl;
    }
    void update(string t){title=t;}
    void issue(int s){if(issued)throw runtime_error("Already issued!");issued=true;student=s;}
    void giveBack(int s){if(!issued||student!=s)throw runtime_error("Cannot return book!");issued=false;student=0;}
};

class Library{
    Book b[100]; int count=0;
    int find(int id){for(int i=0;i<count;i++)if(b[i].getID()==id)return i;return -1;}
    int ask(){int p=find(input("Book ID: "));if(p<0)throw runtime_error("Book not found!");return p;}
    void save(){
        ofstream f("library.txt");if(!f)throw runtime_error("File error!");
        for(int i=0;i<count;i++)f<<b[i].getID()<<"|"<<b[i].isIssued()<<"|"<<b[i].getStudent()<<"|"<<b[i].getTitle()<<endl;
    }
public:
    Library(){
        ifstream f("library.txt");string line,a,s,st,t;
        while(count<100&&getline(f,line)){
            stringstream ss(line);getline(ss,a,'|');getline(ss,s,'|');getline(ss,st,'|');getline(ss,t);
            if(!a.empty())b[count++]=Book(stoi(a),t,stoi(s),stoi(st));
        }
    }
    void add(){
        if(count>=100)throw runtime_error("Library full!");
        int id=input("Book ID: ");if(id<=0||find(id)>=0)throw runtime_error("Invalid ID!");
        string t=text("Book Title: ");if(t.empty())throw runtime_error("Empty title!");
        b[count++]=Book(id,t);save();cout<<"Book Added!\n";
    }
    void display(int sid=0){
        bool found=false;
        for(int i=0;i<count;i++)if(!sid||(b[i].isIssued()&&b[i].getStudent()==sid)){b[i].show();found=true;}
        if(!found)cout<<(sid?"No issued books!":"No books!")<<endl;
    }
    void search(int id){int p=find(id);if(p<0)cout<<"Book Not Found!\n";else b[p].show();}
    void search(string t){
        bool found=false;for(int i=0;i<count;i++)if(b[i].getTitle()==t){b[i].show();found=true;}
        if(!found)cout<<"Book Not Found!\n";
    }
    void searchMenu(){int c=input("1.ID 2.Title: ");if(c==1)search(input("Book ID: "));else if(c==2)search(text("Title: "));else cout<<"Invalid Choice!\n";}
    void update(){int p=ask();string t=text("New Title: ");if(t.empty())throw runtime_error("Empty title!");b[p].update(t);save();cout<<"Updated!\n";}
    void remove(){
        int p=ask();if(b[p].isIssued())throw runtime_error("Book is issued!");
        for(int i=p;i<count-1;i++)b[i]=b[i+1];count--;save();cout<<"Deleted!\n";
    }
    void issue(int s){int p=ask();b[p].issue(s);save();cout<<"Book Issued!\n";}
    void giveBack(int s){int p=ask();b[p].giveBack(s);save();cout<<"Book Returned!\n";}
};
class Student:public Person{
    int id=0; string password;
public:
    void show()override{cout<<"Student: "<<name<<"\nID: "<<id<<endl;}
    void registerStudent(){
        id=input("Create ID: ");if(id<=0)throw runtime_error("Invalid ID!");
        ifstream f("students.txt");string line,a;
        while(getline(f,line)){stringstream ss(line);getline(ss,a,'|');if(a==to_string(id))throw runtime_error("ID exists!");}
        name=text("Name: ");password=text("Password: ");
        ofstream("students.txt",ios::app)<<id<<"|"<<password<<"|"<<name<<endl;
        cout<<"Registration Successful!\n";
    }
    bool login(){
        id=input("Student ID: ");password=text("Password: ");
        ifstream f("students.txt");string line,a,p,n;
        while(getline(f,line)){
            stringstream ss(line);getline(ss,a,'|');getline(ss,p,'|');getline(ss,n);
            if(a==to_string(id)&&p==password){name=n;return true;}
        }
        cout<<"Invalid Login!\n";return false;
    }
    static void records(){
        ifstream f("students.txt");string line,a,p,n;
        while(getline(f,line)){stringstream ss(line);getline(ss,a,'|');getline(ss,p,'|');getline(ss,n);cout<<"ID: "<<a<<" Name: "<<n<<endl;}
    }
    void menu(Library &l){
        int c;do{
            cout<<"\n1.Display 2.Search 3.Issue 4.Return 5.My Books 0.Logout\n";
            try{
                c=input("Choice: ");
                switch(c){
                    case 1:l.display();break;case 2:l.searchMenu();break;case 3:l.issue(id);break;
                    case 4:l.giveBack(id);break;case 5:l.display(id);break;case 0:break;
                    default:cout<<"Invalid Choice!\n";
                }
            }catch(const exception&e){cout<<e.what()<<endl;}
        }while(c!=0);
    }
};

class Admin:public Person{
public:
    void show()override{cout<<"Management Login\n";}
    bool login(){string u=text("Username: "),p=text("Password: ");return u=="admin01"&&p=="admin123";}
    void menu(Library &l){
        int c;do{
            cout<<"\n1.Add 2.Display 3.Search 4.Update 5.Delete 6.Students 0.Logout\n";
            try{
                c=input("Choice: ");
                switch(c){
                    case 1:l.add();break;case 2:l.display();break;case 3:l.searchMenu();break;
                    case 4:l.update();break;case 5:l.remove();break;case 6:Student::records();break;
                    case 0:break;default:cout<<"Invalid Choice!\n";
                }
            }catch(const exception&e){cout<<e.what()<<endl;}
        }while(c!=0);
    }
};

int main(){
    Library lib;int c;
    do{
        cout<<"\n===== LIBRARY MANAGEMENT =====\n1.Register\n2.Student Login\n3.Management Login\n0.Exit\n";
        try{
            c=input("Choice: ");
            if(c==1){Student s;s.registerStudent();}
            else if(c==2){Student s;Person*p=&s;if(s.login()){p->show();s.menu(lib);}}
            else if(c==3){Admin a;Person*p=&a;if(a.login()){p->show();a.menu(lib);}else cout<<"Wrong Login!\n";}
            else if(c!=0)cout<<"Invalid Choice!\n";
        }catch(const exception&e){cout<<"Error: "<<e.what()<<endl;}
    }while(c!=0);
    cout<<"Thank You!\n";return 0;
}