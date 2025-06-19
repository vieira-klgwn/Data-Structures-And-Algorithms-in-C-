#include <iostream>
using namespace std;

class Own{
    public:
    int num;
    string name;
    Own (int a, string na){
        num = a;
        name = na;
        next = NULL;
    }

    Own *next;
};


void display (Own *head){
    while (head != NULL) {
        cout << head -> num << "," << head -> name << "->";
        head = head -> next;

    }
    cout << "null";
}

int main (){
    Own *o1= new Own(1,"asdfghjkl;");
    Own *o2 = new Own(2,"qwertyuiop");
    Own *o3 = new Own(3,"zxcvbnm,.");


    o1 -> next = o2;
    o2 -> next = o3;
    o3 -> next = NULL;

    display(o1);

    return 0;

}