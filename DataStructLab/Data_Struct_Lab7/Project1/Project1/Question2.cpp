#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insert(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    }
    else if (value > root->data) {
        root->right = insert(root->right, value);
    }

    return root;
}

void printPreorder(Node* root, bool& first) {
    if (root == nullptr) {
        return;
    }

    if (!first) {
        cout << " - ";
    }
    cout << root->data;
    first = false;

    printPreorder(root->left, first);
    printPreorder(root->right, first);
}

void printInorder(Node* root, bool& first) {
    if (root == nullptr) {
        return;
    }

    printInorder(root->left, first);

    if (!first) {
        cout << " - ";
    }
    cout << root->data;
    first = false;

    printInorder(root->right, first);
}

void printPostorder(Node* root, bool& first) {
    if (root == nullptr) {
        return;
    }

    printPostorder(root->left, first);
    printPostorder(root->right, first);

    if (!first) {
        cout << " - ";
    }
    cout << root->data;
    first = false;
}

void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int choice;
    int value;

    do {
        cout << "\n1) Insert" << endl;
        cout << "2) Preorder" << endl;
        cout << "3) Inorder" << endl;
        cout << "4) Postorder" << endl;
        cout << "5) Exit" << endl;
        cout << "Enter Your Choice: ";
        cin >> choice;

        bool first = true;

        switch (choice) {
        case 1:
            cout << "Please enter a number: ";
            cin >> value;
            root = insert(root, value);
            break;

        case 2:
            cout << "Preorder: ";
            printPreorder(root, first);
            cout << endl;
            break;

        case 3:
            cout << "Inorder: ";
            printInorder(root, first);
            cout << endl;
            break;

        case 4:
            cout << "Postorder: ";
            printPostorder(root, first);
            cout << endl;
            break;

        case 5:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    freeTree(root);
    return 0;
}