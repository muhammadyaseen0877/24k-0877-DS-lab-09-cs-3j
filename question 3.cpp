#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
    
    Node(int val) {
        data = val;
        left = right = NULL;
        height = 1;
    }
};

class AVLTree {
public:
    Node* root;
    
    AVLTree() {
        root = NULL;
    }
    
    int height(Node* node) {
        if (node == NULL) {
            return 0;
        }
        return node->height;
    }
    
    int getBalance(Node* node) {
        if (node == NULL) {
            return 0;
        }
        return height(node->left) - height(node->right);
    }
    
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        
        x->right = y;
        y->left = T2;
        
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        
        return x;
    }
    
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        
        y->left = x;
        x->right = T2;
        
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        
        return y;
    }
    
    Node* insert(Node* node, int key) {
        if (node == NULL) {
            return new Node(key);
        }
        
        if (key < node->data) {
            node->left = insert(node->left, key);
        } else if (key > node->data) {
            node->right = insert(node->right, key);
        } else {
            return node;
        }
        
        node->height = 1 + max(height(node->left), height(node->right));
        
        int balance = getBalance(node);
        
        if (balance > 1 && key < node->left->data) {
            return rightRotate(node);
        }
        
        if (balance < -1 && key > node->right->data) {
            return leftRotate(node);
        }
        
        if (balance > 1 && key > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        
        if (balance < -1 && key < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        
        return node;
    }
    
    void insert(int key) {
        root = insert(root, key);
    }
    
    void inorder(Node* node) {
        if (node != NULL) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }
    
    void inorder() {
        inorder(root);
    }
    
    void printBalanceFactors(Node* node) {
        if (node != NULL) {
            printBalanceFactors(node->left);
            int balance = getBalance(node);
            cout << "Node " << node->data << " Balance Factor: " << balance << endl;
            printBalanceFactors(node->right);
        }
    }
    
    void printBalanceFactors() {
        printBalanceFactors(root);
    }
    
    int getTreeHeight() {
        return height(root);
    }
};

int main() {
    AVLTree tree;
    
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
    tree.insert(7);
    
    cout << "Tree before inserting 12:" << endl;
    tree.inorder();
    cout << endl;
    
    tree.insert(12);
    
    cout << "Tree after inserting 12:" << endl;
    tree.inorder();
    cout << endl;
    
    cout << "Balance factors for each node:" << endl;
    tree.printBalanceFactors();
    cout << endl;
    
    cout << "Height of the tree: " << tree.getTreeHeight() << endl;
    
    cout << "Final balanced AVL tree after insertion:" << endl;
    tree.inorder();
    cout << endl;
    
    return 0;
}

