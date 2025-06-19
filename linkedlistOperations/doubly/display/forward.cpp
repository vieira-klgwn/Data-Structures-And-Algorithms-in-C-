#include <iostream>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* prev; // Pointer to the previous node
    Node* next; // Pointer to the next node

    Node(int value) : data(value), prev(nullptr), next(nullptr) {}
};

// Function to print the doubly linked list in forward order
void displayForward(Node* head) {
    Node* current = head;
    cout << "Forward: ";
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

// Function to print the doubly linked list in reverse order
void displayReverse(Node* tail) {
    Node* current = tail;
    cout << "Reverse: ";
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->prev;
    }
    cout << endl;
}

// Function to create a doubly linked list and return the head and tail
void createDoublyLinkedList(Node*& head, Node*& tail, const int values[], int size) {
    head = nullptr;
    tail = nullptr;

    for (int i = 0; i < size; i++) {
        Node* newNode = new Node(values[i]);
        if (head == nullptr) {
            // If the list is empty, initialize head and tail
            head = tail = newNode;
        } else {
            // Add the new node at the end
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;

    int values[] = {1, 2, 3, 4, 5};
    int size = sizeof(values) / sizeof(values[0]);

    // Create the doubly linked list
    createDoublyLinkedList(head, tail, values, size);

    // Display the list in forward and reverse order
    displayForward(head);
    displayReverse(tail);

    return 0;
}
