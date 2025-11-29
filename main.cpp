#include <iostream>
#include <fstream>

using namespace std;

enum Color { RED, BLACK };

struct Node {
    string key;
    Color color;
    Node *left, *right, *parent;

    Node(string k) : key(k), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RBTree {
private:
    Node* root;

    void rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rotateRight(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void fixInsert(Node* z) {
        while (z->parent && z->parent->color == RED) {
            Node* gp = z->parent->parent;

            if (z->parent == gp->left) {
                Node* y = gp->right;
                if (y && y->color == RED) {
                    gp->color = RED;
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z = gp;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    gp->color = RED;
                    rotateRight(gp);
                }
            } else {
                Node* y = gp->left;
                if (y && y->color == RED) {
                    gp->color = RED;
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z = gp;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    gp->color = RED;
                    rotateLeft(gp);
                }
            }
        }
        root->color = BLACK;
    }

public:
    RBTree() : root(nullptr) {}

    void insert(string key) {
        Node* z = new Node(key);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;
            if (z->key < x->key) x = x->left;
            else x = x->right;
        }

        z->parent = y;
        if (!y) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;

        fixInsert(z);
    }

    void inorder(Node* n) {
        if (!n) return;
        inorder(n->left);
        //cout << n->key << " ";
        inorder(n->right);
    }

    void print() { inorder(root); cout << endl; }
};

int main() {
    RBTree T;
ifstream file("arbre_million.txt");
    string value;

    if (!file) {
        cerr << "Erreur ouverture fichier !" << endl;
        return 1;
    }

    while (file >> value) {
        T.insert(value);
    }

    T.print();

    file.close();
}
