#include <iostream>
using namespace std;

// Structure to represent a node in a doubly linked list
struct Node {
    int data;       // Data stored in the node
    Node* prev;     // Pointer to the previous node
    Node* next;     // Pointer to the next node
};

class DoublyLinkedList {
private:
    Node* head;     // Pointer to the first node in the list

public:
    // Constructor to initialize an empty doubly linked list
    DoublyLinkedList() : head(NULL) {}

    // Function to insert a new node at the end of the list
    void insertAtEnd(int value) {
        Node* newNode = new Node{value, NULL, NULL};

        if (head == NULL) { // If the list is empty
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL) { // Traverse to the last node
            temp = temp->next;
        }

        temp->next = newNode;     // Update the next of the last node
        newNode->prev = temp;     // Update the prev of the new node
    }

    // Function to delete a node with a given key
    void deleteByKey(int key) {
        // Start from the head of the list
        Node* temp = head;

        // Traverse the list to find the node with the given key
        while (temp != NULL && temp->data != key) {
            temp = temp->next;
        }

        // If the key is not found
        if (temp == NULL) {
            cout << "Key " << key << " not found in the list." << endl;
            return;
        }

        // If the node to be deleted is the head node
        if (temp == head) {
            head = temp->next;        // Update the head pointer
            if (head != NULL) {    // If there's a next node, update its prev pointer
                head->prev = NULL;
            }
        } else {
            // If the node to be deleted is in the middle or end
            temp->prev->next = temp->next; // Update the next pointer of the previous node
            if (temp->next != NULL) {   // If there's a next node, update its prev pointer
                temp->next->prev = temp->prev;
            }
        }

        // Free the memory of the deleted node
        delete temp;
        cout << "Key " << key << " deleted from the list." << endl;
    }

    // Function to display the list in forward order
    void displayForward() {
        Node* temp = head;

        while (temp != NULL) { // Traverse and print each node's data
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    // Create a doubly linked list object
    DoublyLinkedList dll;

    // Insert some values into the list
    dll.insertAtEnd(10);
    dll.insertAtEnd(20);
    dll.insertAtEnd(30);
    dll.insertAtEnd(40);

    // Display the list
    cout << "List: ";
    dll.displayForward();

    // Delete a node with a specific key
    int keyToDelete = 20;
    dll.deleteByKey(keyToDelete);

    // Display the list after deletion
    cout << "List after deleting key " << keyToDelete << ": ";
    dll.displayForward();

    // Attempt to delete a key that doesn't exist
    int invalidKey = 50;
    dll.deleteByKey(invalidKey);

    return 0;
}
