/**
 * @author: Abayo Hirwa Jovin
 */
#include <iostream>
using namespace std;

//Define the node class 
class Node {
public: 
    int data;
    Node* prev;
    Node* next;
    Node(int value) {
        data = value;
        prev = NULL;
        next = NULL;
    }
};

// Function to insert a node at the front of the doubly linked list
Node* insertAtFront(Node* head, int value) {
    // Create a new node
    Node* newNode = new Node(value);
    newNode->next = head;

    // If the list is not empty, update the previous head's prev pointer
    if (head != NULL) {
        head->prev = newNode;
    }

    // Update the head to point to the new node
    head = newNode;

    return head;
}

// Function to display the list
void display(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = NULL; // Initialize the head of the list

    // Insert elements at the front
    head = insertAtFront(head, 10);
    head = insertAtFront(head, 20);
    head = insertAtFront(head, 30);

    // Display the list
    cout << "Doubly Linked List: ";
    display(head);

    return 0;
}
