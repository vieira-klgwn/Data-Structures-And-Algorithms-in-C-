#include <iostream>
using namespace std;

class Node {
    public:
    int data;
    Node* next;

};


 void display(Node *head){
    while(head != NULL){
        cout << head->data << "->";
        head=head->next;
    }
 }

int main (){
    Node* n1 = NULL;
    Node* n2 = NULL;
    Node* n3 = NULL;

    n1 = new Node();
    n2 = new Node();
    n3 = new Node();

    n1->data = 1;
    n2->data = 2;
    n3->data = 3;
    n1->next = n2;
    n2->next = n3;
    n3->next = NULL;
}