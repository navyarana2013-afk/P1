#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;
class student {
    private:
    string name,email,branch;
    int rollno;
    public:
    void input() {
        cout<<"Enter name: ";
        getline(cin,name);
        cout<<"Enter email: ";
        getline(cin,email);
        cout<<"Enter branch: ";
        getline(cin,branch);
        cout<<"Enter roll no: ";
        cin>>rollno;
        cin.ignore(1000,'\n');

    }
    void update() {
        cout<<"Enter new name: ";
        getline(cin,name);
        cout<<"Enter new email: ";
        getline(cin,email);
        cout<<"Enter new branch: ";
        getline(cin,branch);
        cout<<"Enter new roll no: ";
        cin>>rollno;
        cin.ignore(1000,'\n');
    }
    void display() {
        cout<<"Name: "<<name<<endl;
        cout<<"Email: "<<email<<endl;
        cout<<"Branch: "<<branch<<endl;
        cout<<"Roll no: "<<rollno<<endl;
    }
    int getrollno() {
        return rollno;
    }
    void save(ofstream &out) {
        out<<name<<","<<rollno<<","<<email<<","<<branch<<endl;
    }
    bool load(ifstream &in) {
        if (!(in>>rollno))return false;
        in.ignore(1000,'\n');
        getline(in,name);
        getline(in,email);
        getline(in,branch);
        return true;
    }
};
int main() {
    vector<student> students;
    int choice;
    ifstream in("students.txt");
    student s;
    while (s.load(in)) {
        students.push_back(s);
    }
    while(true) {
        cout<<"1.ADD 2.LIST 3.SEARCH 4.DELETE 5.UPDATE 6.EXIT"<<endl;
        if (!(cin>>choice)) {break;}
        cin.ignore(1000,'\n');
        if (choice>6||choice<1)continue;
        if (choice==1) {
            student new_student;
            new_student.input();
            students.push_back(new_student);
        }
        if (choice==2) {
            if (students.empty()) {
                cout<<"No student found"<<endl;
            }
            for (int i=0;i<students.size();i++) {
                students[i].display();
            }

        }
        if (choice==3) {
            int target;
            cout<<"Enter roll number to search";
            cin>>target;
            cin.ignore(1000,'\n');
            bool found=false;
            for (int i=0;i<students.size();i++) {
                if (students[i].getrollno()==target) {
                    students[i].display();
                    found=true;
                }

            }
            if (!found) {
                cout<<"No student found"<<endl;
            }
        }
        if (choice==4) {
            int target;
            cout<<"Enter roll number to delete";
            cin>>target;
            cin.ignore(1000,'\n');
            bool found=false;
            for (int i=0;i<students.size();i++) {
                if (students[i].getrollno()==target) {
                    students.erase(students.begin()+i);
                    found=true;
                    break;
                }
            }
            if (!found) {
                cout<<"No student found"<<endl;
            }
        }
        if (choice==5) {
            int target;
            cout<<"Enter roll number to update";
            cin>>target;
            cin.ignore(1000,'\n');
            bool found=false;
            for (int i=0;i<students.size();i++) {
                if (students[i].getrollno()==target) {
                    students[i].update();
                    found=true;
                }
            }
            if (!found) {
                cout<<"No student found"<<endl;
            }
        }
        if (choice==6) {
            break;
        }
    }
    ofstream out("students.txt");
    for (int i=0;i<students.size();i++) {
        students[i].save(out);
    }
    return 0;
}