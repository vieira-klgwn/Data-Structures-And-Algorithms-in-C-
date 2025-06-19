#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *prev;
    Node *next;
    Node(int value) : data(value), prev(NULL), next(NULL) {}
};

// Function to delete a node from the head of the doubly linked list
Node *deleteFromHead(Node *head)
{
    // Check if the list is empty
    if (head == NULL)
    {
        cout << "List is empty. Nothing to delete." << endl;
        return head;
    }

    // Store the current head node
    Node *temp = head;

    // Update the head to the next node
    head = head->next;

    // If the new head is not null, update its prev pointer to null
    if (head != NULL)
    {
        head->prev = NULL;
    }

    // Free the memory of the old head
    delete temp;

    return head;
}

void display(Node *head)
{
    Node *temp = head;
    while (temp != NULL)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Function to insert a node at the end (for testing purposes)
Node *insertAtEnd(Node *head, int value)
{
    Node *newNode = new Node(value);
    if (head == NULL)
    {
        head = newNode;
        return head;
    }

    Node *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;

    return head;
}

int main()
{
    Node *head = NULL; // Initialize the head of the list

    // Insert elements at the end
    head = insertAtEnd(head, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);

    cout << "Original List: ";
    display(head);

    // Delete nodes from the head
    head = deleteFromHead(head);
    cout << "After deleting from head: ";
    display(head);

    head = deleteFromHead(head);
    cout << "After deleting from head again: ";
    display(head);

    head = deleteFromHead(head);
    cout << "After deleting from head again: ";
    display(head);

    head = deleteFromHead(head);

    return 0;
}
