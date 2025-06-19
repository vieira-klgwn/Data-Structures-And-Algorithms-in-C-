#include <iostream>
using namespace std;


int main () {
    int arr[5] =  {10,20,30,40,50};
    int *pArr = arr;
    cout << " The first element is " << *pArr << endl;
    cout << "The first element is " << *arr << endl;
    for (int i = 0; i < 5; i++){
        cout << "The element at index " << i << "= " << arr[i];
    } 
    cout  << "Using pointer";

    for(int i = 0; i < 5; i++){
        cout << "The element at index " << i << "= ";
    } 

    






    int num = 20;
    int* p = &num;
    cout << "The value of num  " << num << endl;
    cout << "The value of num using a pointer  " << *p << endl;
    cout << "The address of num "   << &num << endl;
    cout << "The address of num1 using a pointer " << p <<endl;
    cout << "The address of pointer p is " << &p << endl;
    *p = 50;
    cout << "After changing values: " << endl;
    cout << "The value of num" << num << endl;
    cout << "The value of num using a pointer " << *p << endl;
    return 0;
}