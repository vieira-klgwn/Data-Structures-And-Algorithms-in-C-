#include <iostream>
using namespace std;

struct Node {
    public:
    int data;
    Node* next;

    Node (int data){
        this->data = data;
        this->next = NULL;
    }
}



Node *insertAtPos(Node *head,int i, int data){
        if (i < 0){
            return head;
        }
        if (i==0 ){
            Node* n = new Node(data);
            n-> next = head;
            head = n;
            return head;
        }
        Node *temp = head;
        int count = 1;
        while (count <= i - 1 && head != NULL){
            temp = temp -> next;
            count++;
        }

        if (head) {
            Node *n = new Node(data);
            n->next = head->next;
            head->next = n;
        }
        return temp;
    }



void display (Node* n) {
    while (n != NULL) {
        cout << n -> data << " ";
        n = n->next;
    }
}

int main () {
    Node* root= NULL;
    Node* second = NULL;
    Node* third = NULL;
    root = new Node(1);
    second = new Node(2);
    third = new Node(3);
    

    root -> next = second;
    second -> next = third;
    Node* head = root;
    head = insertAtPos(head,4,250);
    head = insertAtPos(head,2,25);
    display(head);
    return 0;

}


Node *deleteNode{
    if (head == NULL) {
        cout <<" Empty Linked List";
        return;
    }

    if (head-> next == NULL){
        head = NULL;
        return;
    }
    Node *temp = head;

    while (temp-> next != NULL){
        temp = temp->next
    }

    
}