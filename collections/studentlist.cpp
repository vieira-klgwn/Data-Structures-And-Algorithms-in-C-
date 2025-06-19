#include <iostream>
using namespace std;

class Student{
    public:
    int code;
    string name;
    string school;
    int age;
     
    Student *next;


    Student () {}
    Student (int c, string n, string s, int a){
        code = c;
        name = n;
        school = s;
        age = a;
        next = NULL;

    }

    
    




};

void display(Student *head){
        while (head != NULL){
            cout << head -> code << " " << head-> name << " " << head -> school << " " << head -> age << " -> ";
            head = head -> next;
         }
        cout << " null " << endl; 
    }


int main () {

    Student *s1 = new Student(1,"Vieira","RCA",17);
    Student *s2 = new Student(2,"Yanis","RCA",16);
    Student *s3 = new Student(3,"Friend","RCA",16);


    s1 -> next = s2;
    s2 -> next = s3;
    s3 -> next = NULL;

    display(s1);





    return 0;
}