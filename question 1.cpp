#include <iostream>
using namespace std;

struct Node {
    int rollNumber;
    Node* left;
    Node* right;
    int height;

    Node(int rollNumber) rollNumber(rollNumber), left(NULL), right(NULL), height(1) {}
};

int height(Node* node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

int balanceFactor(Node* node) {
    if (node == NULL) {
        return 0;
    }
    return height(node->left) - height(node->right);
}

int max(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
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

Node* insert(Node* root, int rollNumber) {
    if (root == NULL) {
        return new Node(rollNumber);
    }

    if (rollNumber < root->rollNumber) {
        root->left = insert(root->left, rollNumber);
    }
    else if (rollNumber > root->rollNumber) {
        root->right = insert(root->right, rollNumber);
    }
    else {
        return root;
    }

    root->height=1 + max(height(root->left), height(root->right));

    int balance = balanceFactor(root);

    if (balance>1 && rollNumber<root->left->rollNumber) {
        return rightRotate(root);
    }

    if (balance<-1 && rollNumber>root->right->rollNumber) {
        return leftRotate(root);
    }

    if (balance> 1 && rollNumber>root->left->rollNumber) {
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance<-1 && rollNumber<root->right->rollNumber) {
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(Node* root) {
    if (root!=NULL) {
        inorder(root->left);
        cout << root->rollNumber << " ";
        inorder(root->right);
    }
}

int main() {
    Node* root=NULL;

    root=insert(root, 10);
    root=insert(root, 20);
    root=insert(root, 30);
    root=insert(root, 40);
    root=insert(root, 50);
    root=insert(root, 15);

    cout<<"Inorder traversal after insertion: ";
    inorder(root);
    cout<<endl;

    return 0;
}

