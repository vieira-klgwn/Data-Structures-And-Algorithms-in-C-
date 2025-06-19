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
    CircularLinkedList() : head(nullptr) {}

    // Function to insert a node at the end (for testing deletion)
    void insertAtEnd(int value) {
        Node* newNode = new Node{value, nullptr};
        if (head == nullptr) { // If the list is empty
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

    // Function to delete a node at a given position
    void deleteAtPosition(int position) {
        if (head == nullptr) { // If the list is empty
            cout << "List is empty. Deletion not possible." << endl;
            return;
        }

        if (position == 1) { // Deleting the first node
            Node* temp = head;

            // If the list has only one node
            if (head->next == head) {
                head = nullptr;
                delete temp; // Free the memory
                return;
            }

            // Traverse to the last node to update its `next` pointer
            Node* last = head;
            while (last->next != head) {
                last = last->next;
            }
            last->next = head->next; // Point the last node to the second node
            head = head->next;       // Update the head
            delete temp;             // Free the memory
            return;
        }

        // Traverse to the node just before the desired position
        Node* temp = head;
        int count = 1;
        while (count < position - 1 && temp->next != head) {
            temp = temp->next;
            count++;
        }

        // Check if the position is valid
        if (temp->next == head || temp->next == nullptr) {
            cout << "Position out of range. Deletion not possible." << endl;
            return;
        }

        // Delete the node
        Node* nodeToDelete = temp->next; // Node to be deleted
        temp->next = nodeToDelete->next; // Bypass the node
        delete nodeToDelete;            // Free the memory
    }

    // Function to display the circular linked list
    void display() {
        if (head == nullptr) { // If the list is empty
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

    // Insert some nodes for testing
    cll.insertAtEnd(10);
    cll.insertAtEnd(20);
    cll.insertAtEnd(30);
    cll.insertAtEnd(40);
    cll.insertAtEnd(50);

    cout << "Original list: ";
    cll.display();

    // Delete at position 1
    cll.deleteAtPosition(1);
    cout << "After deleting position 1: ";
    cll.display();

    // Delete at position 3
    cll.deleteAtPosition(3);
    cout << "After deleting position 3: ";
    cll.display();

    // Attempt to delete at an invalid position
    cll.deleteAtPosition(10);
    cout << "After attempting to delete position 10: ";
    cll.display();

    return 0;
}
