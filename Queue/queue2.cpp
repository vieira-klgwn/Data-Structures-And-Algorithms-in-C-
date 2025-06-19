#include<iostream>
using namespace std;
int n=100;
int queue[100],front=-1,rear=-1;
int size=0;
void enqueue(int val){
    if(rear==n-1){
        cout<<"Queue Full"<<endl;
    }
    else{
        if(front==-1){
            front=0;
        }
        rear++;
        queue[rear]=val;

    }
}
void dequeue(){
    if(front==-1){
        cout<<"Queue is empty"<<endl;
    }
    cout<<"The removed element is"<<queue[front]<<endl;
    front++;

}
void display(){
    if(front==-1){
        cout<<"Queue is empty"<<endl;
    }
    for(int i=front;i<=rear;i++){
        cout<<"Element at i="<<i<<" "<<queue[i]<<endl; 
    }
}
int peek(){
    if(front==-1){
        cout<<"Queue is empty"<<endl;
        return 0;
    
    }

    return queue[front];
}

int main(){
    cout<<peek()<<endl;
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();
    dequeue();
    dequeue();
    display();
    cout<<peek()<<endl;
    
    return 0;
}

