#include <iostream>
using namespace std;

class Node {
    int data;
    Node *next;

    public Node(int da){
        data = da;
        next = NULL;

    }

    int display (Node *head) {
        while (head != NULL) {
            cout << head -> data << "->"
            head = head -> next;
        }
        cout << "NULL";
    }


};


int main () {
    Node* n1 = NULL;
    Node* n2 = NULL;

    
    
        


    n1 -> next = n2;
    n2 -> next = n3;
    n3 -> next = n4;
    n4 -> next = NULL;
    return 0;
}