#include <iostream>
using namespace std;

struct Patient{
    public:
    int capacity;
    int front;
    int rear;
    int size;

    Patient(int cap) {
        this->capacity = cap;
        front = rear = -1;
        size++;

    }

    
    
};
