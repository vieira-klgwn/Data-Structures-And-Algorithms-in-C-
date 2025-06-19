#include <iostream>
using namespace std;

class Node {
    public:
    int data;
    Node *next;

};

void display(Node *head) {
    while (head != NULL) {
        cout << head -> data << "->";
        head = head -> next;
    }
    cout <<"NULL" <<endl;
}

int main () {
    Node *n1 = new Node ();
    Node *n2 = new Node ();
    Node *n3 = new Node ();
    Node *n4 = new Node ();

    n1 -> data = 10;
    n1 -> next = n2;
    n2 -> data = 20;
    n2 -> next = n3;
    n3 -> data = 30;
    n3 -> next = n4;
    n4 -> data = 40;
    n4 -> next = NULL;

    display(n1);


    

}


/*Anothere way to do it*/
//    --- That is done by adding the constructor in the codes and assign data in the nodes,

class Node {
    public:
    int data;
    Node *next;

    Node(Node nodename){
        this.n1 = nodename;
    }

};

void display(Node *head) {
    while (head != NULL) {
        cout << head -> data << "->";
        head = head -> next;
    }
    cout <<"NULL" <<endl;
}

int main () {
    Node *n1 = new Node(10);
    Node *n2 = new Node(20);
    Node *n3 = new Node(30);
    Node *n4 = new Node(40);
    Node *n5 = new Node 50);

    n1 -> data = 10;
    n1 -> next = n2;
    n2 -> data = 20;
    n2 -> next = n3;
    n3 -> data = 30;
    n3 -> next = n4;
    n4 -> data = 40;
    n4 -> next = NULL;

    display(n1);


    

}





