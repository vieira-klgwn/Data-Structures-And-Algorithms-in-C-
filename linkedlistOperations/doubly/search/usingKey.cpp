#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

class DoublyLinkedList {
private:
    Node* head;

public:
    DoublyLinkedList() : head(nullptr) {}

    // Insert at the end
    void insertAtEnd(int value) {
        Node* newNode = new Node{value, nullptr, nullptr};
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->prev = temp;
    }

     // search for a node with a given key
    Node* searchByKey(int key) {
        // Start from the head of the list
        Node* temp = head;

        // Traverse the list node by node
        while (temp != NULL) {
            // If the key matches the current node's data, return the node
            if (temp->data == key) {
                return temp; // Key found
            }

            // Move to the next node in the list
            temp = temp->next;
        }

        // If the key is not found in the list, return NULL
        return NULL;
    }

    // Display the list
    void displayForward() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    DoublyLinkedList dll;

    // Insert some values
    dll.insertAtEnd(10);
    dll.insertAtEnd(20);
    dll.insertAtEnd(30);

    // Display the list
    cout << "List: ";
    dll.displayForward();

    // Search for a key
    int key = 20;
    Node* result = dll.searchByKey(key);
    if (result != nullptr) {
        cout << "Key " << key << " found with value: " << result->data << endl;
    } else {
        cout << "Key " << key << " not found." << endl;
    }

    return 0;
}
