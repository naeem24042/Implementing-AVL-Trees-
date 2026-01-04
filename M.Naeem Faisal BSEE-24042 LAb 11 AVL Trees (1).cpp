#include <iostream>
// Here i have used the max() function from helping website named as Geeks for Geeks for getting the max value 
#include <algorithm>
using namespace std;
// here i have created a Node for a AVL Trees
struct Node {
    // here i have declared a variable for storing the value and pointer to left and right node of an AVL Tree
    int data;
    Node* left_child;
    Node* right_child;
    // Initially declraing the height of a node 
    int height;
// Here constructor is created by dynamic memory allocation so that program not ends and creating a new Node 
    Node(int value) {
        data = value;
        left_child = NULL;
        right_child = NULL;
        height = 1;
    }
};
// this function will retunr the value of the height to the node 
int height(Node* n) {
    if (n == NULL)
        return 0;
    return n->height;
}
// Here i created this function which will calculate the balance factor of a node
// As we learned this formula described in the books and AVL trees slides :  Balance factor = height(left subtree) - height(right subtree)
int getBalance(Node* n) {
    if (n == NULL)
        return 0;
    return height(n->left_child) - height(n->right_child);
}

//Here i used this when our tree becomes Left-Left (LL) unbalanced
// Rotates subtree to the right to balance it
Node* rightRotate(Node* parent) {
    Node* child = parent->left_child;
    Node* grandChild = child->right_child;

    child->right_child = parent;
    parent->left_child = grandChild;

    parent->height = max(height(parent->left_child), height(parent->right_child)) + 1;
    child->height = max(height(child->left_child), height(child->right_child)) + 1;

    return child;
}

// Here i used this one when my tree becomes Right-Right (RR) unbalanced
// Rotates subtree to the left to balance it
Node* leftRotate(Node* parent) {
    Node* child = parent->right_child;
    Node* grandChild = child->left_child;

    child->left_child = parent;
    parent->right_child = grandChild;

    parent->height = max(height(parent->left_child), height(parent->right_child)) + 1;
    child->height = max(height(child->left_child), height(child->right_child)) + 1;

    return child;
}
// Here we are Inserting a value in the AVL tree and keeps it balanced
Node* insertNode(Node* parent_tree, int value) {
// here is the insertion as in the binary search trees
    if (parent_tree == NULL) {
        return new Node(value);
    }
    if (value == parent_tree->data) {
        cout << "Value already exists!" << endl;
        return parent_tree;
    }

    if (value < parent_tree->data) {
        parent_tree->left_child = insertNode(parent_tree->left_child, value);
    }
    else {
        parent_tree->right_child = insertNode(parent_tree->right_child, value);
    }
// For the updation in height of node
    parent_tree->height = 1 + max(height(parent_tree->left_child),
        height(parent_tree->right_child));
    int balance = getBalance(parent_tree);

 // For ( LL) rotatation for balancing
    if (balance > 1 && value < parent_tree->left_child->data) 
    {
        return rightRotate(parent_tree);
    }
// (RR) rotatation for balancing
    if (balance < -1 && value > parent_tree->right_child->data) 
    {
        return leftRotate(parent_tree);
    }
 // (LR) rotatation for balancing
    if (balance > 1 && value > parent_tree->left_child->data) 
    {
        parent_tree->left_child = leftRotate(parent_tree->left_child);
        return rightRotate(parent_tree);
    }
 // (RL) rotatation for balancing
    if (balance < -1 && value < parent_tree->right_child->data) 
    {
        parent_tree->right_child = rightRotate(parent_tree->right_child);
        return leftRotate(parent_tree);
    }
    return parent_tree;
}
// Here is the in_order traversal according to the lab task
void inorder(Node* root) {
    if (root == NULL)
        return;
    inorder(root->left_child);
    cout << root->data << " ";
    inorder(root->right_child);
}
int main() {
    Node* parent_tree = NULL;
    int choice, value;
    do {
        cout << "  Menu  " << endl;
        cout << "1. Insert node" << endl;
        cout << "2. Inorder Traversal" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1: {
            cout << "Enter value to insert: ";
            cin >> value;
            parent_tree = insertNode(parent_tree, value);
            break;
        }
        case 2: {
            if (parent_tree == NULL) {
                cout << "Empty Tree!" << endl;
            }
            else {
                cout << "Inorder Traversal is: ";
                inorder(parent_tree);
                cout << endl;
            }
            break;
        }
        case 3: {
            cout << "Exit" << endl;
            break;
        }
        default: {
            cout << "Invalid choice!" << endl;
        }
        }
    } while (choice != 3);
    return 0;
}
