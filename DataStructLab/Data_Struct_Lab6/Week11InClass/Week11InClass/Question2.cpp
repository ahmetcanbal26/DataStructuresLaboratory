#include <iostream>
using namespace std;

struct node {
    int data;
    struct node* left;
    struct node* right;
};

// Insert function
node* insert(node* root, int data, int position) {

    node* newNode = new node;

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    if (position == 1) {
        return newNode;
    }

    int highest = 1;

    while (highest * 2 <= position) {
        highest = highest * 2;
    }

    node* current = root;

    int bit = highest / 2;

    while (bit > 1) {

        if (position & bit)
            current = current->right;
        else
            current = current->left;

        bit = bit / 2;
    }

    if (position & bit)
        current->right = newNode;
    else
        current->left = newNode;

    return root;
}

// Preorder Traversal
void preorder(node* root) {

    if (root == NULL)
        return;

    cout << root->data << " ";

    preorder(root->left);
    preorder(root->right);
}

// Inorder Traversal
void inorder(node* root) {

    if (root == NULL)
        return;

    inorder(root->left);

    cout << root->data << " ";

    inorder(root->right);
}

// Postorder Traversal
void postorder(node* root) {

    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    cout << root->data << " ";
}

// Delete Tree
void deleteTree(node* root) {

    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

int main() {

    node* root = NULL;

    int values[] = { 4, 6, 12, 45, 7, 1 };

   
    int positions[] = { 1, 3, 2, 7, 6, 5 };

    for (int i = 0; i < 6; i++) {

        root = insert(root, values[i], positions[i]);

    }

    cout << "Preorder traversal option 2: ";
    preorder(root);

    cout << endl;

    cout << "Inorder traversal option 2: ";
    inorder(root);

    cout << endl;

    cout << "Postorder traversal option 2: ";
    postorder(root);

    cout << endl;

    deleteTree(root);

    return 0;
}