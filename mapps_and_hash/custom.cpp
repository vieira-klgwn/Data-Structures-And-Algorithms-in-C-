#include <iostream>
#include <string>

using namespace std;

// Node of the BST
struct Node {
    string key;
    int value;
    Node* left;
    Node* right;

    Node(string k, int v) : key(k), value(v), left(NULL), right(NULL) {}
};

// Map class
class StringIntMap {
private:
    Node* root = NULL;

    // Insert helper
    Node* insert(Node* node, const string& key, int value) {
        if (!node) return new Node(key, value);

        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else
            node->value = value;  // update if key exists

        return node;
    }

    // Get helper
    bool get(Node* node, const string& key, int& out) const {
        if (!node) return false;

        if (key == node->key) {
            out = node->value;
            return true;
        } else if (key < node->key) {
            return get(node->left, key, out);
        } else {
            return get(node->right, key, out);
        }
    }

    // In-order traversal (sorted display)
    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left);
        cout << node->key << ": " << node->value << endl;
        inorder(node->right);
    }

    //Cleanup
    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
public:
    ~StringIntMap() {
        destroy(root);
    }
    void insert(const string& key, int value) {
        root = insert(root, key, value);
    }
    bool get(const string& key, int& out) const {
        return get(root, key, out);
    }
    void display() const {
        inorder(root);
    }


    int main() {
    StringIntMap students;

    students.insert("Aline", 19);
    students.insert("Kwizera", 22);
    students.insert("Mukamana", 20);
    students.insert("Niyonkuru", 21);
    students.insert("Iradukunda", 23);
    students.insert("Uwase", 18);
    students.insert("Hirwa", 24);
    students.insert("Ishimwe", 20);

    cout << " Students and their ages (in order):" << endl;
    students.display();

    cout << endl;

    int age;
    string query = "Mukamana";
    if (students.get(query, age)) {
        cout << query << " afite imyaka: " << age << endl;
    } else {
        cout << query << " ntiwabonywe." << endl;
    }

    return 0;
}



};