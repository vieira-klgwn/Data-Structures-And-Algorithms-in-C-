#include <iostream>
using namespace std;

// Node class definition
class Node {
public:
    int data;
    Node* next;

    // Constructor to initialize a node
    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
};

// Function to display the linked list
void display(Node* head) {
    while (head != NULL) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}



Node* deleteAtEnd (Node* head) {
    Node* temp = head;
    Node* secondlast = head;

    while (secondlast-> next->next != NULL) {
        secondlast=secondlast->next;
    }

    delete secondlast->next;
    secondlast->next= NULL;
    return temp;
}

// Function to delete the first node in the linked list
void deleteAtTheBeginning(Node*& head) {
    if (head == NULL) { // Check if the list is empty
        cout << "The list is empty. Nothing to delete." << endl;
        return;
    }

    Node* temp = head; // Store the current head node
    head = head->next; // Update head to the next node
    delete temp;       // Free memory of the original head node
}


Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* curr = head;
    Node* nextNode = NULL;

    while(curr != NULL) {
        nextNode = curr->next;
        curr->next = prev;
        prev= curr;
        curr = nextNode;
    }

    return prev;


}

Node *midpoint (Node *a, Node* b) {
    //base case

    if(b== NULL){
        return b;
    }

    if(a== NULL) {
        return a;
    }

    if(A->data < b->data){
        c = a;
        c->next = merge(a->next,b);
    }
    else {
        c = b;
        c->next = merge(a,b-next);
    }

    return c;
} 

int main() {
    // Creating nodes
    Node* n1 = new Node(50);
    Node* n2 = new Node(15);
    Node* n3 = new Node(30);
    Node* n4 = new Node(27);
    Node* n5 = new Node(40);

    // Linking nodes
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n5;

    cout << "Original list:" << endl;
    display(n1);

    cout << "Deleting the first node..." << endl;
    deleteAtTheBeginning(n1);
    deleteAtEnd(n1);

    cout << "List after deletion:" << endl;
    display(n1);
    cout << "reversed......." << endl;
    reverseList(n1);
    display(n1);

    return 0;
}



Node *merge_sort (Node *head){
    //base case
    if(head == NULL|| head->next == NULL ){
        return head;
    }

    //recursive case
    // step 1: divide the linked list into 
    //two equal linked lists.


    Node* mid = midpoint(head);
    Node *a= head;
    Node *b = mid-> next;
    mid->next = NULL;

    //step 2: recursively sort the smaller 
    // linked list

    a = merge_sort(a);
    b = merge_sort(b);

    // step 3: merge the sorted linked list 
    Node *c = merge(a,b);
    return c; 

}































