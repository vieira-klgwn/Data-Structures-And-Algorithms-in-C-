#include <iostream>
using namespace std;


#include<iostream>
using namespace std;

class Node {
   public:
     int data;
     Node *next;

     Node(int d){
       data = d;
       next = NULL;
     }
};
void print(Node *head){
    Node *temp = head;
    while(temp!=NULL){
  cout<<temp->data<<"->";
        temp = temp->next;
    }
    cout<<"NULL"<<endl;
}

Node* userData(){
    int data;
    cout << "Add a number to LL or -1 to exit "  << endl;
    cin >> data;

    Node *head = NULL; // LL is empty 

    while (data != -1){
        //creating LL 
        Node *n = new Node(data);
        // 1st node
        if (head == NULL){
            head = n;
        }else {
            n -> next = head;
            head = n;
        }
    
    }
    return head;
}

int main(){
   Node *head = userData();
   print(head);
   return 0;
}



