#include <iostream>
#include <algorithm>
using namespace std;

// Structure for an AVL Tree node
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// Get the height of a node
int getHeight(Node* node) {
    if (node == nullptr)
        return 0;

    return node->height;
}

// Calculate the balance factor
int getBalance(Node* node) {
    if (node == nullptr)
        return 0;

    return getHeight(node->left) -
           getHeight(node->right);
}

// Update the height of a node
void updateHeight(Node* node) {
    node->height = 1 + max(
        getHeight(node->left),
        getHeight(node->right)
    );
}

// Right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Insert a new element into the AVL Tree
Node* insert(Node* node, int value) {

    // Step 1: Perform normal BST insertion
    if (node == nullptr)
        return new Node(value);

    if (value < node->data)
        node->left = insert(node->left, value);

    else if (value > node->data)
        node->right = insert(node->right, value);

    else
        return node; // Ignore duplicates

    // Step 2: Update height
    updateHeight(node);

    // Step 3: Calculate balance factor
    int balance = getBalance(node);

    // Step 4: Check the four imbalance cases

    // LL Case
    if (balance > 1 &&
        value < node->left->data) {
        return rightRotate(node);
    }

    // RR Case
    if (balance < -1 &&
        value > node->right->data) {
        return leftRotate(node);
    }

    // LR Case
    if (balance > 1 &&
        value > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL Case
    if (balance < -1 &&
        value < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Step 5: Return balanced node
    return node;
}

// Display the tree using inorder traversal
void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Display tree structure sideways
void displayTree(Node* root, int space = 0) {
    if (root == nullptr)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    displayTree(root->left, space);
}

// Main function
int main() {

    Node* root = nullptr;

    // Given elements
    int values[] = {
        40, 30, 50, 20, 60,
        35, 45, 46, 41, 70
    };

    int n = sizeof(values) / sizeof(values[0]);

    // Insert the given elements
    for (int i = 0; i < n; i++) {
        root = insert(root, values[i]);
    }

    cout << "AVL Tree before inserting 44:" << endl;
    inorder(root);

    // Insert new element 44
    cout << "\n\nInserting 44..." << endl;

    root = insert(root, 44);

    cout << "\nAVL Tree after inserting 44:" << endl;
    inorder(root);

    cout << "\n\nFinal AVL Tree structure:" << endl;
    displayTree(root);

    cout << "\nBalance Factor of Root: "
         << getBalance(root) << endl;

    return 0;
}