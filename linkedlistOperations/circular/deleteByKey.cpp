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

    // Function to insert at the end (for testing the deletion function)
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
    // delete a node with a given key
    void deleteNode(int key) {
        if (head == nullptr) { // If the list is empty
            cout << "List is empty. Cannot delete." << endl;
            return;
        }
        Node* temp = head;
        Node* prev = nullptr;

        // Case 1: The node to be deleted is the only node in the list
        if (head->data == key && head->next == head) {
            delete head;
            head = nullptr;  // Set head to nullptr since the list is now empty
            cout << "Key " << key << " deleted." << endl;
            return;
        }

        // Case 2: The node to be deleted is the head node
        if (head->data == key) {
            // Find the last node to update the last node's next pointer
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = head->next; // Last node now points to the second node
            Node* oldHead = head;
            head = head->next; // Update head to the next node
            delete oldHead;    // Delete the old head node
            cout << "Key " << key << " deleted from the head." << endl;
            return;
        }

        // Case 3: The node to be deleted is in the middle or at the end
        while (temp->data != key && temp->next != head) {
            prev = temp;
            temp = temp->next;
        }

        // If the key was not found in the list
        if (temp->data != key) {
            cout << "Key " << key << " not found." << endl;
            return;
        }

        // Node found, delete it
        prev->next = temp->next; // Previous node points to the next node of the current node
        delete temp; // Delete the current node
        cout << "Key " << key << " deleted." << endl;
    }

    // Function to display the circular linked list
    void display() {
        if (head == nullptr) { // If the list is empty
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

    // Delete nodes using keys
    cll.deleteNode(20); // Key 20 exists
    cll.deleteNode(50); // Key 50 does not exist
    cll.display();      // Show the updated list

    // Delete head node
    cll.deleteNode(10); // Key 10 exists (head node)
    cll.display();

    return 0;
}
