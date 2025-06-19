#include<iostream>
#include<map>
using namespace std;

int main() {
    //Creating a map
    unordered_map<string,int> myStock;
    

    //Inserting a new key-value pair
    myStock["apple"] = 100;
    myStock["banana"] = 200;
    myStock["cherry"] = 300;

    //Retrieving the value associated with a key 
    int qty = myStock["banana"];
    //Updating the value assocaited with a key
    myStock["banana"] = 250;
    qty = myStock["banana"];
    cout << "Updated value for key banana :" << qty <<endl;

    //Removing a key value pair
    myStock.erase("cherry");

    //Iterating ovet he key-value pair in the map
    cout << "Key value pairs in the map:" <<endl;
    for (const auto& pair: myStock) {
        cout << pair.first << " : " << pair.second <<endl;

    }

    return 0;
 }