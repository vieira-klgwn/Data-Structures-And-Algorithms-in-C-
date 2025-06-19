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

    // Function to insert at the end (for testing the search function)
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

    // Search for a given key
    void search(int key) {
        if (head == NULL) { // If the list is empty
            cout << "List is empty. Key not found." << endl;
            return;
        }

        Node* temp = head; // Start from the head node
        int position = 1;  // To track the position of the node

        do {
            if (temp->data == key) { // If the key is found
                cout << "Key " << key << " found at position " << position << "." << endl;
                return;
            }
            temp = temp->next; // Move to the next node
            position++;
        } while (temp != head); // Stop when back at the head

        // If key is not found
        cout << "Key " << key << " not found in the list." << endl;
    }

    // Function to display the circular linked list
    void display() {
        if (head == NULL) { // If the list is empty
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = head; // Start from the head node
        cout << "Circular Linked List: ";
        do {
            cout << temp->data << " "; // Print the current node's data
            temp = temp->next;         // Move to the next node
        } while (temp != head);        // Stop when back at the head
        cout << endl;
    }
};

int main() {
    CircularLinkedList cll;

    // Insert some nodes for testing
    cll.insertAtEnd(10);
    cll.insertAtEnd(20);
    cll.insertAtEnd(30);
    cll.insertAtEnd(40);

    // Display the list
    cll.display();

    // Search for a key in the list
    cll.search(20); // Key exists
    cll.search(50); // Key does not exist

    return 0;
}
