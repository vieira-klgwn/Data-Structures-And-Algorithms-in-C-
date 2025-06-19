#include <iostream>
using namespace std;

class Student {

    public:
    
    int id;
    string name;
    Student* next;
    Student(int id,string name){
        this->id=id;
        this->name=name;
        this->next=nullptr;
        
    }

};

void display(Student* head){

    if (head == nullptr) {  // Handle empty list case
        cout << "List is empty!" << endl;
        return;
    }



    Student* temp = head;
    while (temp != nullptr){
        cout << temp->id <<":"<< temp->name << "----->";
        temp = temp->next;


    }
    cout <<"NULL" <<endl;


}

int lengthOfLinkedList(Student* head){
    Student* temp =  head;
    int count = 0;


    while(temp != nullptr){
        count ++;
        temp = temp->next;
    }
    return count;
}

void insertAtHead(Student*& head,int code,string name){
    Student* newNode = new Student(code,name);

    newNode->next = head;
    head = newNode;



}

void insertAtTail(Student*& head, int id, string name){
    Student* newNode = new Student(id,name);
    Student* temp = head;
    while (temp->next != nullptr){
        temp= temp-> next;
    }
    temp->next = newNode;
    newNode->next = nullptr;

}



int main() {
    Student* s1 = new Student (1,"Vieira");
    Student* s2 =new Student(2,"Manzi");
    Student* s3 = new Student(3,"Benny");
    s1->next = s2;
    s2->next = s3;
    s3->next = nullptr; 
    insertAtHead(s1,4,"Yanis");
    insertAtTail(s1,5,"Ntwali");
    display(s1);
    cout <<"There are "<<lengthOfLinkedList(s1)<<" students in this collection";



    return 0;


    
}



