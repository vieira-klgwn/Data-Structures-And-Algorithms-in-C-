class Node {
public:
    int data;    // Value stored in the node
    Node* next;  // Pointer to the next node

    // Constructor to initialize the node
    Node(int value) {
        data = value;
        next = nullptr;
    }
};


class CircularLinkedList {
private:
    Node* tail; // Pointer to the tail of the list

public:
    // Constructor to initialize an empty list
    CircularLinkedList() {
        tail = nullptr;
    }

    // Function to insert a node at the beginning
    void insertAtBeginning(int value) {
        Node* newNode = new Node(value);
        if (!tail) { // If the list is empty
            tail = newNode;
            tail->next = tail; // Points to itself
        } else {
            newNode->next = tail->next; // Point to head
            tail->next = newNode; // Update tail to point to the new head
        }
        cout << "Inserted " << value << " at the beginning.\n";
    }

    // Function to insert a node at the end
    void insertAtEnd(int value) {
        Node* newNode = new Node(value);
        if (!tail) { // If the list is empty
            tail = newNode;
            tail->next = tail; // Points to itself
        } else {
            newNode->next = tail->next; // Point to head
            tail->next = newNode; // Update the current tail's next
            tail = newNode; // Update tail to the new node
        }
        cout << "Inserted " << value << " at the end.\n";
    }

    // Function to display the list
    void display() {
        if (!tail) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = tail->next; // Start from head
        cout << "List: ";
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != tail->next); // Stop when we reach the starting point
        cout << "\n";
    }
};


int main() {
    CircularLinkedList cll;

    // Insertion at the beginning and end
    cll.insertAtBeginning(10);
    cll.insertAtEnd(20);
    cll.insertAtEnd(30);
    cll.insertAtBeginning(5);

    // Display the list
    cll.display();

    return 0;
}


