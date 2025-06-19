#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node() {} // Default constructor
    Node(int d)
    {
        data = d;
        next = NULL;
    }
};

// Template is not necessary for this display function
void display(Node *head)
{
    while (head != NULL)
    {
        cout << head->data << "->";
        head = head->next; // Advance to the next node
    }
    cout << "NULL" << endl;
}

// Add a node at the head of the list
Node *addAtHead(Node *head, int data)
{
    Node *newNode = new Node(data);
    if (head == NULL)
    {
        head = newNode; // Corrected logic: Make the new node the head
    }
    else
    {
        newNode->next = head; // Link the new node to the current head
        head = newNode;       // Update head
    }
    return head;
}

// Add a node at the tail of the list
Node *addAtTail(Node *head, int data)
{
    Node *newNode = new Node(data);
    if (head == NULL)
    {
        return newNode; // If list is empty, the new node becomes the head
    }
    Node *current = head;
    while (current->next != NULL)
    {
        current = current->next; // Traverse to the last node
    }
    current->next = newNode; // Link the new node at the tail
    return head;
}

int main()
{
    Node *n1 = new Node(15); // Initialize node with data
    Node *n2 = new Node(20); // Second node
    Node *n3 = new Node(30); // Third node

    // Link the nodes to form the initial list
    n1->next = n2;
    n2->next = n3;

    Node *head = n1;

    // Add a new node at the head
    head = addAtHead(head, 25);

    // Add a new node at the tail
    head = addAtTail(head, 40);

    // Display the final linked list
    display(head);

    return 0;
}
