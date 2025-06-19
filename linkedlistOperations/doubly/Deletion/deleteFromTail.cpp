#include <iostream>
using namespace std;

struct Node {
    int data;       // Stores the data of the node
    Node* prev;     // Pointer to the previous node
    Node* next;     // Pointer to the next node
};

// Function to delete a node from the tail of the doubly linked list
Node* deleteFromTail(Node* head) {
    // Check if the list is empty
    if (head == NULL) {
        cout << "List is empty. Nothing to delete." << endl;
        return; // Exit the function if there are no nodes to delete
    }

    // Check if the list has only one node
    if (head->next == NULL) {
        // If there's only one node, delete it and update the head to null
        delete head;
        head = NULL;
        return;
    }

    // Traverse to the last node
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next; // Move to the next node until reaching the last one
    }

    // Update the second last node's next pointer to null
    temp->prev->next = nullptr;

    // Free the memory of the last node
    delete temp; // Delete the node pointed to by `temp`
}

// Function to display the list
void display(Node* head) {
    // Traverse the list from the head and print each node's data
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " "; // Print the data of the current node
        temp = temp->next;         // Move to the next node
    }
    cout << endl; // End the line after printing all nodes
}

// Function to insert a node at the end of the list
void insertAtEnd(Node*& head, int value) {
    // Create a new node with the given value
    Node* newNode = new Node;
    newNode->data = value; // Assign the value to the new node
    newNode->prev = nullptr;
    newNode->next = nullptr;

    // If the list is empty, set the new node as the head
    if (head == nullptr) {
        head = newNode;
        return;
    }

    // Traverse to the end of the list
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next; // Move to the next node until reaching the last one
    }

    // Link the new node at the end of the list
    temp->next = newNode;
    newNode->prev = temp;
}

int main() {
    Node* head = nullptr; // Initialize the head of the list as empty

    // Insert elements at the end of the list
    insertAtEnd(head, 10); // Insert 10
    insertAtEnd(head, 20); // Insert 20
    insertAtEnd(head, 30); // Insert 30

    cout << "Original List: ";
    display(head); // Display the list: 10 20 30

    // Use a loop to delete all nodes from the tail one by one
    while (head != nullptr) {
        deleteFromTail(head); // Delete the last node
        cout << "After deleting from tail: ";
        display(head); // Display the updated list
    }

    return 0;
}
