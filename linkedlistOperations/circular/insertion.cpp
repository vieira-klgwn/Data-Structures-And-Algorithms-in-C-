#include <iostream>
using namespace std;

struct Node {
    int data;       // Data stored in the node
    Node* next;     // Pointer to the next node
};

class CircularLinkedList {
private:
    Node* head;     // Pointer to the head of the list

public:
    // Constructor
    CircularLinkedList() : head(NULL) {}

    // Function to insert at the beginning
    void insertAtBeginning(int value) {
        Node* newNode = new Node{value, NULL};
        if (head == NULL) { // If the list is empty
            head = newNode;
            head->next = head; // Point to itself to form a circle
        } else {
            Node* temp = head;
            // Traverse to the last node
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode; // Link the last node to the new node
            newNode->next = head; // Point the new node to the current head
            head = newNode;       // Update the head to the new node
        }
    }

    // Function to insert at the end
    void insertAtEnd(int value) {
        Node* newNode = new Node{value, NULL};
        if (head == NULL) { // If the list is empty
            head = newNode;
            head->next = head; // Point to itself to form a circle
        } else {
            Node* temp = head;
            // Traverse to the last node
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode; // Link the last node to the new node
            newNode->next = head; // Complete the circle
        }
    }

    // Function to insert at a specific position
    void insertAtPosition(int value, int position) {
        Node* newNode = new Node{value, NULL};
        if (position == 1) { // Insertion at the beginning
            insertAtBeginning(value);
            return;
        }

        Node* temp = head;
        int count = 1;

        // Traverse to the node just before the desired position
        while (count < position - 1 && temp->next != head) {
            temp = temp->next;
            count++;
        }

        if (temp->next == head && count < position - 1) {
            // If position is beyond the list length
            cout << "Position out of range. Inserting at the end instead." << endl;
            insertAtEnd(value);
        } else {
            // Insert the new node at the desired position
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }

    // Function to display the circular linked list
    void display() {
        if (head == NULL) { // If the list is empty
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head;
        do {
            cout << temp->data << " "; // Print the current node's data
            temp = temp->next;         // Move to the next node
        } while (temp != head);        // Stop when we come back to the head
        cout << endl;
    }
};

int main() {
    CircularLinkedList cll;

    // Insert at the beginning
    cll.insertAtBeginning(10);
    cll.insertAtBeginning(20);
    cout << "After inserting at the beginning: ";
    cll.display();

    // Insert at the end
    cll.insertAtEnd(30);
    cll.insertAtEnd(40);
    cout << "After inserting at the end: ";
    cll.display();

    // Insert at a specific position
    cll.insertAtPosition(25, 3); // Insert 25 at position 3
    cout << "After inserting 25 at position 3: ";
    cll.display();

    cll.insertAtPosition(5, 1);  // Insert 5 at position 1
    cout << "After inserting 5 at position 1: ";
    cll.display();

    cll.insertAtPosition(50, 10); // Attempt to insert at an out-of-range position
    cout << "After inserting 50 at position 10: ";
    cll.display();

    return 0;
}
