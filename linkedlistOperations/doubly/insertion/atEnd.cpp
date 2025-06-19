#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int value) : data(value), prev(NULL), next(NULL) {}
};

// Function to insert a node at the end of the doubly linked list
Node* insertAtTail(Node* head, int value) {
    // Create a new node
    Node* newNode = new Node(value);

    // If the list is empty, make the new node the head
    if (head == NULL) {
        return newNode;
    }

    // Traverse to the last node
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // Update pointers to insert the new node at the end
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

// Function to display the list
void display(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " <->";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = NULL; // Initialize the head of the list

    // Insert elements at the end
    head = insertAtTail(head,30);
    head = insertAtTail(head, 20);
    head = insertAtTail(head, 30);

    // Display the list
    cout << "Doubly Linked List: ";
    display(head);

    return 0;
}
